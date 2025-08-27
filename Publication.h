
#ifndef SENECA_PUBLICATION_H__
#define SENECA_PUBLICATION_H__

#include "Date.h"
#include "Lib.h"
#include "Utils.h"

namespace sdds {

	class Publication : public Streamable {

		char* m_title;

		char* m_shelfId;

		int m_membership;

		int m_libRef;

		Date m_date;

		void reset();

		bool isValidShelfID(const char* m_shelfId);

	public:
		Publication();

		virtual ~Publication();

		virtual void set(int member_id);

		void setRef(int value);

		void setTitle(const char* title);

		void setShelfId(const char* sheldIf);

		void resetDate();

		virtual char type() const;

		bool onLoan() const;

		Date checkoutDate() const;

		bool operator==(const char* title) const;

		operator const char* () const;

		int getRef() const;

		std::ostream& write(std::ostream& os = std::cout) const override;

		std::istream& read(std::istream& is = std::cin) override;

		bool conIO(std::ios& io) const override;

		operator bool() const override;

		Publication& operator=(const Publication&);

		Publication(const Publication&);
	};

}; 

#endif