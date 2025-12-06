// ServiceRecorder.h

#ifndef SERVICE_RECORDER
#define SERVICE_RECORDER

#include <string>
#include <vector>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>
#include "../include/DataModels.h"
using namespace std;

struct ServiceRecorder
{
	ServiceRecorder();
	int bill_service(const string&, const string&, const string&);

	// service records getter
	const vector<ServiceRecord>& getRecordedServices() const;

	// set up databases
	void setMemberDB(Database<Member>* db);
	void setProviderDB(Database<Provider>* db);
	void setServiceDB(Database<Service>* db);

	private:
		Database<Provider>* providerDB;
		Database<Member>* memberDB;
		Database<Service>* serviceDB;
		vector<ServiceRecord> recordedServices;

		//helper methods
		bool validate_provider(const string&);
		bool validate_member(const string&);
		bool validate_service(const string&);
};

#endif // SERVICE_RECORDER
