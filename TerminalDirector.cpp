// TerminalDirector.cpp

#include <cstdlib>  // for system()
#include <limits>   // for cin.ignore()
#include <string>
#include "../include/TerminalDirector.h"
#include "../include/AuthManager.h"
#include "../include/ServiceRecorder.h"
#include "../include/ReportGenerator.h"
using namespace std;

TerminalDirector::TerminalDirector()
{
}

TerminalDirector::TerminalDirector(DirManager* dm, ServiceRecorder* sr,
		ReportGenerator* rg): dirManager(dm), serviceRecorder(sr), reportGenerator(rg)
{
}

/* MENUS */
// clear the screen
void TerminalDirector::clearScreen()
{
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

/* INJECTIONS */

// inject auth manager
void TerminalDirector::setAuthManager(AuthManager* manager)
{
	authManager = manager;
}

// inject dir manager
void TerminalDirector::setDirectoryManager(DirManager* dm)
{
	dirManager = dm;
}

// inject service recorder
void TerminalDirector::setServiceRecorder(ServiceRecorder* sr)
{
	serviceRecorder = sr;
}

// inject accounting manager
void TerminalDirector::setAcctManager(AcctManager* am)
{
	acctManager = am;
}

// inject report generator
void TerminalDirector::setReportGenerator(ReportGenerator* rg)
{
	reportGenerator = rg;
}

// main menu
void TerminalDirector::mainMenu()
{
	int choice = 0;
	string providerID;
	while (choice != 4) {
		clearScreen();
		cout << "\nChocAn Data Processing System\n";
		cout << "-----------------------------\n";
		cout << "1. Provider Menu\n";
		cout << "2. Manager Menu\n";
		cout << "3. System Operator Menu\n";
		cout << "4. Exit\n\n";

		// make sure it's an integer and it's between 1 and 4
		getInt(choice);
		switch (choice) {
			case 1:
				while (true) {
					cout << "Enter your 9-digit Provider ID (or 'q' to quit): ";
					cin >> providerID;

					if (providerID == "q" || providerID == "Q") {
						cout << "Returning to main menu" << endl;
						break;
					}

					cout << "Authenticating Provider ID: " << providerID << endl;
					Role role = authManager->authenticate(providerID);
					cout << "Authentication done. Role: " << static_cast<int>(role) << endl;
					if (role == Role::Provider) {	
						providerMenu(providerID);
						break;
					} else {
						cout << "Access Denied: Invalid Provider ID.\n";
					}
				}
				break;
			case 2:
				managerMenu();
				break;
			case 3:
				systemOperatorMenu();
				break;
			case 4:
				cout << "Saving data and exiting...\n";
				dirManager->saveAll();
				break;
			default:
				cout << "Invalid choice. Please try again.\n";
		}
	}
}

// provider menu
void TerminalDirector::providerMenu(const string & providerID)
{
	Provider* provider = dirManager->getProviderDBPtr()->findId(providerID);
    if (!provider) {
        cout << "Error: Provider not found.\n";
        return;
    }

	int choice = 0;
	while (choice != 4) {
		clearScreen();

		// personalized welcome
        cout << "Welcome, " << provider->get_name();
		cout << " (ID: " << provider->get_id() << ")\n";
        cout << "=======================================\n";

		cout << "\nProvider Menu\n";
		cout << "-------------\n";
		cout << "1. Verify Member\n";
		cout << "2. Bill Service\n";
		cout << "3. Service Code Directory\n";
		cout << "4. Return to Main Menu\n\n";
		cout << "Enter choice: ";
		getInt(choice);
		
		switch (choice) {
			case 1:
				verifyMember();
				break;
			case 2:
				billService(provider->get_id());
				break;
			case 3:
				cout << "Service Code Directory\n";
				printDirectory();
				cout << "Press Enter to continue...";
				cin.ignore();
				cin.get();
				break;
			case 4:
				return;
			default:
				cout << "Invalid choice. Please try again.\n";
				continue;
		}
	}
}

// manager menu
void TerminalDirector::managerMenu()
{
	int choice = 0;
	while (choice != 4) {
		clearScreen();
		cout << "\nManager Menu\n";
		cout << "------------\n";
		cout << "1. Generate All Weekly Reports\n";
		cout << "2. Generate Member Report\n";
		cout << "3. Generate Provider Report\n";
		cout << "4. Return to Main Menu\n\n";
		cout << "Enter choice: ";
		getInt(choice);
		
		switch (choice) { // a bunch of broken code commented out here
			case 1:
				allWeeklyReportsMenu();
				break;
			case 2:
				memberReportMenu();
				break;
			case 3:
				providerReportMenu();
				break;
			case 4:
				return;
			default:
				cout << "Invalid choice. Please try again.\n";
		}
	}
}

void TerminalDirector::allWeeklyReportsMenu()
{
	cout << "Generate All Weekly Reports\n";
	reportGenerator->writeAllReports(dirManager->getProviderDB(),
		dirManager->getMemberDB(), serviceRecorder->getRecordedServices(),
		"output");
	cout << "All weekly reports generated." << endl;
	cout << "Press Enter to continue...";
	cin.ignore();
	cin.get();
}

void TerminalDirector::memberReportMenu()
{
	bool found = false;
	cout << "Generate Member Report\n";
	string memberIDs;
	cout << "Enter 9-digit Member ID: ";
	cin >> memberIDs;
	for (size_t i = 0; i < dirManager->getMemberDB().getData().size(); ++i) {
		if (dirManager->getMemberDB().getData()[i].get_id() == memberIDs) {
			reportGenerator->writeMemberReport(dirManager->getMemberDB().getData()[i],
				serviceRecorder->getRecordedServices(), "output");
			cout << "Member report generated" << endl;
			found = true;
			break;
		}
	}
	if (!found)
		cout << "Member not found" << endl;
	cout << "Press Enter to continue...";
	cin.ignore();
	cin.get();
}

void TerminalDirector::providerReportMenu()
{
	bool found = false;
	cout << "Generate Provider Report\n";
	string providerIDs;
	cout << "Enter 9-digit Provider ID: ";
	cin >> providerIDs;
	for(size_t i = 0; i < dirManager->getProviderDB().getData().size(); ++i) {
		if(dirManager->getProviderDB().getData()[i].get_id() == providerIDs) {
			reportGenerator->writeProviderReport(dirManager->getProviderDB().getData()[i],
				dirManager->getServiceDB(), "output");
			cout << "Provider report generated" << endl;
			found = true;
			break;
		}
	}
	if(!found)
		cout << "Provider not found" << endl;
	cout << "Press Enter to continue...";
	cin.ignore();
	cin.get();
}

// system operator menu
void TerminalDirector::systemOperatorMenu()
{
	int choice = 0;
	while (choice != 4) {
		clearScreen();
		cout << "\nSystem Operator Menu\n";
		cout << "--------------------\n";
		cout << "1. Manage Members\n";
		cout << "2. Manage Providers\n";
		cout << "3. Manage Services\n";
		cout << "4. Return to Main Menu\n\n";
		cout << "Enter choice: ";
		getInt(choice);
		
		switch (choice) {
			case 1:
				memberManagementMenu();
				break;
			case 2:
				providerManagementMenu();
				break;
			case 3:
				serviceManagementMenu();
				break;
			case 4:
				return;
			default:
				cout << "Invalid choice. Please try again.\n";
		}
	}
}

// member management menu
void TerminalDirector::memberManagementMenu()
{
	int choice = 0;
	while (choice != 3) {
		clearScreen();
		cout << "\nMember Management\n";
		cout << "-----------------\n";
		cout << "1. Add New Member\n";
		cout << "2. Remove Member\n";
		cout << "3. Return to System Operator Menu\n\n";
		cout << "Enter choice: ";
		getInt(choice);
		
		switch (choice) {
			case 1:
				addMemberMenu();
				break;
			case 2:
				removeMemberMenu();
				break;
			case 3:
				return;
			default:
				cout << "Invalid choice. Please try again.\n";
		}
	}
}

void TerminalDirector::addMemberMenu() // may not entirely be correct
{
	string id, name, address, city, state, zip, status;
	Database<Member>* memberDB = dirManager->getMemberDBPtr();

	cout << "Add New Member\n";
	cout << "Enter ID of Member to add (9 digits): ";
	cin >> id;

	if (id.length() != 9) {
		cout << "Error: ID must be exactly 9 digits!" << endl;
		waitForEnter();
		return;
	}

	if (memberDB->findId(id)) {
		cout << "Member ID already exists!" << endl;
		waitForEnter();
		return;
	}

	cin.ignore();
	cout << "Enter name: ";
	getline(cin, name);
	cout << "Enter address: ";
	getline(cin, address);
	cout << "Enter city: ";
	getline(cin, city);
	cout << "Enter 2 letter state: ";
	getline(cin, state);

	while (state.length() != 2) {
		cout << "Error: State must be 2 letters." << endl;
		cout << "Enter 2 letter state: ";
		getline(cin, state);
	}

	cout << "Enter 5 digit ZIP code: ";
	getline(cin, zip);

	while (zip.length() != 5) {
		cout << "Error: ZIP code must be 5 digits." << endl;
		cout << "Enter 5 digit ZIP code: ";
		getline(cin, zip);
	}

	cout << "Enter member status (\"active\" or \"inactive\"): ";
	getline(cin, status);

	Member newMember(name, address, city, state, zip, id, status);
	memberDB->saveEntry(&newMember);
	memberDB->saveToFile("data/members.txt");

	cout << "Member added successfully!" << endl;
	cout << "Press Enter to continue...";
	//waitForEnter();
}

void TerminalDirector::removeMemberMenu() // may not be entirely correct
{
	cout << "Remove New Member\n";
	string id, name, address, city, state, zip;
	Database<Member>* memberDB = dirManager->getMemberDBPtr();

	cout << "Enter Member ID to remove: ";
	cin >> id;
	Member* toRemove = memberDB->findId(id);

	if (!toRemove) {
		cout << "Member not found." << endl;
		waitForEnter();
		return;
	}

	memberDB->removeEntry(toRemove);
	memberDB->saveToFile("data/members.txt");

	cout << "Member removed successfully!" << endl;
	cout << "Press Enter to continue...";
	waitForEnter();
}

// provider management menu
void TerminalDirector::providerManagementMenu()
{
	int choice = 0;
	while (choice != 3) {
		clearScreen();
		cout << "\nProvider Management\n";
		cout << "-------------------\n";
		cout << "1. Add Provider\n";
		cout << "2. Remove Provider\n";
		cout << "3. Return to System Operator Menu\n\n";
		cout << "Enter choice: ";
		getInt(choice);

		switch (choice) {
			case 1:
				addProviderMenu();
				break;
			case 2:
				removeProviderMenu();
				break;
			case 3:
				return;
			default:
				cout << "Invalid choice. Please try again.\n";
		}
	}
}

void TerminalDirector::addProviderMenu() // add provider
{
	string id, name, address, city, state, zip;
	Database<Provider>* providerDB = dirManager->getProviderDBPtr();

	cout << "Enter ID of Provider to add (9 digits): ";
	cin >> id;

	if (id.length() != 9) {
		cout << "Error: ID must be exactly 9 digits!" << endl;
		waitForEnter();
		return;
	}

	if (providerDB->findId(id)) {
		cout << "Provider ID already exists!" << endl;
		waitForEnter();
		return;
	}

				cin.ignore();
				cout << "Enter name: ";
				getline(cin, name);
				cout << "Enter address: ";
				getline(cin, address);
				cout << "Enter city: ";
				getline(cin, city);
				cout << "Enter 2 letter state: ";
				getline(cin, state);
				cout << "Enter 5 digit ZIP code: ";
				getline(cin, zip);

	Provider newProvider(name, address, city, state, zip, id);
	providerDB->saveEntry(&newProvider);
	providerDB->saveToFile("data/providers.txt");

	cout << "Provider added successfully!" << endl;
	waitForEnter();
}

void TerminalDirector::removeProviderMenu() // remove provider
{
	string id, name, address, city, state, zip;
	Database<Provider>* providerDB = dirManager->getProviderDBPtr();

	cout << "Enter Provider ID to remove: ";
	cin >> id;
	Provider* toRemove = providerDB->findId(id);

	if (!toRemove) {
		cout << "Provider not found." << endl;
		waitForEnter();
		return;
	}

	providerDB->removeEntry(toRemove);
	providerDB->saveToFile("data/providers.txt");

	cout << "Provider removed successfully!" << endl;
	waitForEnter();
}

// service management menu
void TerminalDirector::serviceManagementMenu()
{
	int choice = 0;
	while (choice != 3) {
		clearScreen();
		cout << "\nService Management\n";
		cout << "------------------\n";
		cout << "1. Add Service\n";
		cout << "2. Remove Service\n";
		cout << "3. Return to System Operator Menu\n\n";
		cout << "Enter choice: ";
		getInt(choice);
		
		switch (choice) {
			case 1:
				addServiceMenu();
				break;
			
			case 2:
				removeServiceMenu();
				break;
			
			case 3:
				return;
			default:
				cout << "Invalid choice. Please try again.\n";
		}
	}
}

void TerminalDirector::addServiceMenu()
{
	string name, code, desc;
	double fee = 0.0;
	Database<Service>* serviceDB = dirManager->getServiceDBPtr();

	cout << "Enter service name (max 20 characters): ";
	getline(cin, name);

	while (name.length() > 20) {
		cout << "Error: Service name must be 20 characters or fewer." << endl;
		cout << "Enter service name (max 20 characters): ";
		getline(cin, name);
	}

	cout << "Enter 6 digit service code: ";
	getline(cin, code);

	while (code.length() != 6) {
		cout << "Error: Service code must be exactly 6 digits." << endl;
		cout << "Enter 6 digit service code: ";
		getline(cin, code);
	}

	// check if service code already exists
	if (serviceDB->findId(code)) {
		cout << "Error: Service code already exists." << endl;
		waitForEnter();
		return;
	}

	cout << "Enter service fee: ";
	cin >> fee;

	if (fee < 0.0) {
		cout << "Error: Fee cannot be a negative number" << endl;
		cout << "Enter service fee: ";
		cin >> fee;
	}

	cout << "Enter service description: ";
	getline(cin, desc);

	Service newService(name, desc, code, fee);
	serviceDB->saveEntry(&newService);
	serviceDB->saveToFile("data/services.txt");

	cout << "Service added successfully!" << endl;
	waitForEnter();
}

void TerminalDirector::removeServiceMenu()
{
	string name, code, desc;
	Database<Service>* serviceDB = dirManager->getServiceDBPtr();

	cout << "Enter 6 digit service code to remove: ";
	cin >> code;

	Service* toRemove = serviceDB->findId(code);
	if (!toRemove) {
		cout << "Error: Service not found." << endl;
		waitForEnter();
		return;
	}

	serviceDB->removeEntry(toRemove);
	serviceDB->saveToFile("data/services.txt");

	cout << "Service removed successfully!" << endl;
	waitForEnter();
}

/* HELPER METHODS */

void TerminalDirector::waitForEnter() const
{
	cout << "\nPress Enter to continue...";
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear buffer
    cin.get(); // Wait for Enter
}

// prompt and validate member
Member *TerminalDirector::promptAndValidateMember()
{
    cout << "Enter 9-digit Member ID: ";
    string memberId;
    cin >> memberId;

    Member* member = nullptr;

    if (!authManager->verify_member(memberId, member)) {
        cout << "\nInvalid Member Number.\n";
        waitForEnter();
        return nullptr;
    }
    else if (member->get_status() == "suspended") {
        cout << "\nMember Suspended.\n";
        waitForEnter();
        return nullptr;
    }

    return member;
}

// verify member
void TerminalDirector::verifyMember()
{
	clearScreen();
	cout << "Verify Member\n";
    cout << "-------------\n";

    Member* member = promptAndValidateMember();
    if (member) {
        cout << "\nValidated: " << member->get_name() << '\n';
        waitForEnter();
    }
}

// bill service
void TerminalDirector::billService(const string& providerID)
{
	clearScreen();
	cout << "Bill Service\n";
	cout << "------------\n";

	// get member
	Member* member = promptAndValidateMember();
	if (!member)
		return;

	// get service code
	cout << "Enter 6-digit Service Code: ";
    string serviceCode;
    cin >> serviceCode;

	cin.ignore(); // clear newline

    // 3. Delegate to ServiceRecorder
    int result = serviceRecorder->bill_service(providerID, member->get_id(), serviceCode);

    switch (result) {
        case 0:
            cout << "\nService successfully recorded.\n";
            break;
        case 1:
            cout << "\nBilling failed: Invalid provider number.\n";
            break;
        case 2:
            cout << "\nBilling failed: Invalid member number.\n";
            break;
        case 3:
            cout << "\nBilling failed: Invalid service code.\n";
            break;
        default:
            cout << "\nUnknown error occurred.\n";
            break;
    }

    waitForEnter();
}

void TerminalDirector::printDirectory()
{
	clearScreen();
	cout << "ChocAn Service Code Directory\n" << endl;

	Database<Service>* serviceDB = dirManager->getServiceDBPtr();
	const vector<Service>& services = serviceDB->getData();

	if(services.empty()) {
		cout << "No service codes found" << endl;
	} else {
		for(const Service& service : services) {
			cout << "Service Code: " << service.get_id() << endl;
			cout << "Service Name: " << service.get_name() << endl;
			cout << "Service Fee: $" << service.get_fee() << endl;
		}
	}
}

//verifies input is not a letter
void TerminalDirector::getInt(int& integer)
{
	while (true) {
		cout << "\nEnter a valid number(1-4): ";
		cin >> integer;

		if (cin.fail() || cin.peek() != '\n') {
			cout << "Please enter a valid integer." << endl;
			cin.clear();
			cin.ignore(100, '\n');
		} else {
			cin.ignore(100, '\n');
			break;
		}
	}
}
