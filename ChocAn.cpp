// ChocAn.cpp

#include "include/ChocAnSystem.h"
#include "include/DataModels.h"
#include "include/TerminalDirector.h"
#include "include/AuthManager.h"
#include "include/DirectoryManager.h"
#include "include/AccountingManager.h"
#include "include/ServiceRecorder.h"
#include "include/ReportGenerator.h"

int main()
{
	ChocAnSystem chocAn; // create data center
	
	// Load data from files
	// members
	chocAn.dirM.loadMembers("data/members.txt");
	// providers
	chocAn.dirM.loadProviders("data/providers.txt");
	// load services
	chocAn.dirM.loadServices("data/services.txt");
	
	// main menu
	chocAn.termD.mainMenu();

	return 0;
}
