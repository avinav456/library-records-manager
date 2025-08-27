#define _CRT_SECURE_NO_WARNINGS

#include "LibApp.h"
#include "Book.h"
#include "Publication.h"
#include "PublicationSelector.h"

#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

namespace sdds {
    LibApp::LibApp(const char* filename)
        : m_changed(false), m_mainMenu("Seneca Library Application"),
        m_exitMenu(
            "Changes have been made to the data, what would you like to do?"),
        m_pubMenu("Choose the type of publication:"), m_filename(nullptr) {
        m_mainMenu << "Add New Publication"
            << "Remove Publication"
            << "Checkout publication from library"
            << "Return publication to library";
        m_exitMenu << "Save changes and exit"
            << "Cancel and go back to the main menu";
        m_pubMenu << "Book"
            << "Publication";

        m_filename = new char[strlen(filename) + 1];
        strcpy(m_filename, filename);
        m_nolp = 0;
        m_llrn = 0;

        for (int i = 0; i < SENECA_LIBRARY_CAPACITY; i++) {
            m_ppa[i] = nullptr;
        }

        load();
    }

    LibApp::~LibApp() {
        delete[] m_filename;
        for (int i = 0; i < m_nolp; i++) {
            delete m_ppa[i];
        }
    }

    bool LibApp::confirm(const char* message) {
        Menu confirmMenu(message);
        confirmMenu << "Yes";
        unsigned int selection = confirmMenu.run();
        if (selection == 0) {
            cout << "\n";
        }
        return selection == 1;
    }

    void LibApp::load() {
        cout << "Loading Data\n";
        ifstream infile(m_filename);
        char type{};
        int i;
        for (i = 0; infile; i++) {
            infile >> type;
            infile.ignore();
            if (infile) {
                Publication* pub = nullptr;
                if (type == 'P') {
                    pub = new Publication;
                }
                else if (type == 'B') {
                    pub = new Book;
                }

                if (pub) {
                    m_ppa[i] = pub;
                    infile >> *m_ppa[i];
                    m_nolp++;
                    m_llrn = m_ppa[i]->getRef() + 1;
                }
            }
        }

        infile.close();
    }
    void LibApp::save() {
        cout << "Saving Data\n";
        ofstream outfile(m_filename);

        for (int i = 0; i < m_nolp; i++) {
            if (m_ppa[i]->getRef() != 0) {
                outfile << *m_ppa[i];
                outfile << "\n";
            }
        }
    }

    int LibApp::search(int mode) {
        PublicationSelector pSelector("Select one of the following found matches:");

        unsigned int selection = m_pubMenu.run();
        if (selection == 0) {
            cout << "Aborted!\n\n";
            return -1;
        }

        cout << "Publication Title: ";
        char title[256];
        cin.getline(title, 256);

        for (int i = 0; i < m_nolp; i++) {
            if ((selection == 1 && m_ppa[i]->type() == 'B') ||
                (selection == 2 && m_ppa[i]->type() == 'P')) {

                if (m_ppa[i]->getRef() != 0 && m_ppa[i]->operator==(title)) {

                    if (mode == SEARCH_ALL) {
                        pSelector << m_ppa[i];
                    }
                    else if (mode == SEARCH_ON_LOAN && m_ppa[i]->onLoan()) {
                        pSelector << m_ppa[i];
                    }
                    else if (mode == SEARCH_AVAILABLE && !m_ppa[i]->onLoan()) {
                        pSelector << m_ppa[i];
                    }
                }
            }
        }
        int libRef = -1;
        if (pSelector) {
            pSelector.sort();
            libRef = pSelector.run();
            if (libRef == 0) {
                cout << "Aborted!\n\n";
            }
        }
        else {
            cout << "No matches found!\n\n";
        }

        return libRef;
    }

    Publication* LibApp::getPub(int libRef) {
        for (int i = 0; i < m_nolp; i++) {
            if (m_ppa[i]->getRef() == libRef) {
                return m_ppa[i];
            }
        }
        return nullptr;
    }

    void LibApp::newPublication() {
        if (m_nolp == SENECA_LIBRARY_CAPACITY) {
            cout << "Library is at its maximum capacity!\n\n";
            return;
        }

        cout << "Adding new publication to the library\n";
        Publication* pub = nullptr;
        unsigned int selection = m_pubMenu.run();

        if (selection == 0) {
            cout << "Aborted!\n\n";
            return;
        }
        else if (selection == 1) {
            pub = new Book;
        }
        else {
            pub = new Publication;
        }

        cin >> *pub;
        if (cin.fail()) {
            delete pub;
            cin.ignore();
            cin.clear();
            cout << "Aborted!\n\n";
            return;
        }

        if (!*pub) {
            cout << "Failed to add publication!\n";
            delete pub;
            return;
        }

        bool confirmed = confirm("Add this publication to the library?");
        if (confirmed) {
            pub->setRef(m_llrn++);

            m_ppa[m_nolp++] = pub;

            m_changed = true;
            cout << "Publication added\n\n";
        }
        else {
            delete pub;
            cout << "Aborted!\n\n";
        }
    }

    void LibApp::removePublication() {
        cout << "Removing publication from the library\n";
        int libRef = search(SEARCH_ALL);
        Publication* pub = getPub(libRef);
        if (pub == nullptr) {
            return;
        }
        cout << *pub << endl;
        bool confirmed = confirm("Remove this publication from the library?");
        if (confirmed) {
            pub->setRef(0);
            m_changed = true;
            cout << "Publication removed\n\n";
        }
    }

    void LibApp::checkOutPub() {
        cout << "Checkout publication from the library\n";
        int libRef = search(SEARCH_AVAILABLE);
        Publication* pub = getPub(libRef);
        if (pub == nullptr) {
            return;
        }
        cout << *pub << endl;
        bool confirmed = confirm("Check out publication?");
        if (confirmed) {
            int membership;
            bool invalidMembership = true;
            cout << "Enter Membership number: ";
            do {
                cin >> membership;
                if (cin.fail() || membership < 10000 || membership > 99999) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid membership number, try again: ";
                }
                else {
                    invalidMembership = false;
                }
            } while (invalidMembership);
            m_changed = true;
            pub->set(membership);
            cout << "Publication checked out\n\n";
        }
    }

    void LibApp::returnPub() {
        cout << "Return publication to the library\n";
        int libRef = search(SEARCH_ON_LOAN);
        Publication* pub = getPub(libRef);
        if (pub == nullptr) {
            return;
        }

        cout << *pub << endl;
        bool confirmed = confirm("Return Publication?");
        if (confirmed) {
            const Date today;
            const Date checkoutDate = pub->checkoutDate();
            int daysLate = today - checkoutDate - SENECA_MAX_LOAN_DAYS;
            if (daysLate > 0) {
                double penalty = daysLate * 0.5;

                cout << "Please pay $" << setprecision(2) << fixed << penalty
                    << " penalty for being " << daysLate << " days late!\n";

                pub->set(0);
            }

            m_changed = true;
            cout << "Publication returned\n\n";
        }
    }

    void LibApp::run() {
       
        bool done = false;
        while (!done) {
            unsigned int selection = m_mainMenu.run();
            switch (selection) {
            case 1:
                newPublication();
                break;
            case 2:
                removePublication();
                break;
            case 3:
                checkOutPub();
                break;
            case 4:
                returnPub();
                break;
            default:
                if (m_changed) {
                    unsigned int exitSelection = m_exitMenu.run();
                    if (exitSelection == 1) {
                        save();
                        done = true;
                    }
                    else if (exitSelection == 2) {
                        cout << "\n";
                        break;
                    }
                    else {
                        bool confirmed =
                            confirm("This will discard all the changes are you sure?");
                        if (confirmed) {
                            done = true;
                        }
                    }
                }
                else {
                    done = true;
                }
                break;
            }
        }
        cout << "\n";
        cout << "-------------------------------------------\n";
        cout << "Thanks for using Seneca Library Application\n";
    }
} 