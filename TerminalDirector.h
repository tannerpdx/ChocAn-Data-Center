// TerminalDirector.h

#ifndef TERMINAL_DIRECTOR_H
#define TERMINAL_DIRECTOR_H

#include <iostream>
#include <cstdlib>  // for system()
#include <limits>   // for cin.ignore()
#include <string>
#include "../include/DataModels.h"
#include "../include/AuthManager.h"
#include "../include/DirectoryManager.h"
#include "../include/AccountingManager.h"
#include "../include/ServiceRecorder.h"
#include "../include/ReportGenerator.h"

using std::cin;
using std::cout;
using std::endl;

struct TerminalDirector
{	
	TerminalDirector();
	TerminalDirector(DirManager*, ServiceRecorder*, ReportGenerator*);
	// startup menu
	void mainMenu();

	// set dependencies
	void setAuthManager(AuthManager* manager);
	void setDirectoryManager(DirManager* dm);
	void setServiceRecorder(ServiceRecorder* sr);
	void setReportGenerator(ReportGenerator* rg);
	void setAcctManager(AcctManager* am);

	// verify member
	void verifyMember();

	// bill service
	void billService(const string& providerID);

	// utils
	void waitForEnter() const;
	void getInt(int&);
	Member* promptAndValidateMember();

	private:
		// injections
		AuthManager* authManager = nullptr; // shared AuthManger
		DirManager* dirManager = nullptr; // shared DirManager
		AcctManager* acctManager = nullptr; // shared AcctManager
		ServiceRecorder* serviceRecorder = nullptr; // shared ServiceRecorder
		ReportGenerator* reportGenerator = nullptr; // shared ReportGenerator

		// utilities
		void clearScreen();

		// Top-level menus
		void providerMenu(const string &);
		void managerMenu();
		void systemOperatorMenu();

		// Manager submenu functions
		void allWeeklyReportsMenu();
		void memberReportMenu();
		void providerReportMenu();

		// SysOp submenu functions
		void memberManagementMenu();
		void addMemberMenu();
		void removeMemberMenu();

		void providerManagementMenu();
		void addProviderMenu();
		void removeProviderMenu();

		void serviceManagementMenu();
		void addServiceMenu();
		void removeServiceMenu();

		void printDirectory();

		// helper methods here for input validation, navigation, etc
};

#endif // TERMINAL_DIRECTOR_H
