#ifndef SENECA_LIBAPP_H
#define SENECA_LIBAPP_H

#include "Lib.h"
#include "Menu.h"
#include "Publication.h"

namespace sdds {
	class LibApp {
		bool m_changed;
		Menu m_mainMenu;
		Menu m_exitMenu;
		Menu m_pubMenu;
		char* m_filename;
		Publication* m_ppa[SENECA_LIBRARY_CAPACITY];
		int m_nolp;
		int m_llrn;

		bool confirm(const char* message);
		void load();
		void save();
		int search(int mode);
		Publication* getPub(int libRef);
		void newPublication();
		void removePublication();
		void returnPub();
		void checkOutPub();

	public:
		LibApp(const char* filename);
		~LibApp();
		void run();
	};
} 
#endif 