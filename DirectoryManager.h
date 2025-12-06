// DirectoryManager.h

#ifndef DIRECTORYMANAGER_H
#define DIRECTORYMANAGER_H

#include "../include/DataModels.h"
#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

struct DirManager // directory manager
{
	DirManager();
	~DirManager();

	// load members
	bool loadMembers(const string &);
	Database<Member>* getMemberDBPtr();

	// load providers
	bool loadProviders(const string &);
	Database<Provider>* getProviderDBPtr();

	// load services
	bool loadServices(const string &);
	Database<Service>* getServiceDBPtr();

	// get service by code
	Service* getServiceByCode(const string&);

	bool saveAll();

	// getters to use in TerminalDirector
	const Database<Member>& getMemberDB();
	const Database<Provider>& getProviderDB();
	const Database<Service>& getServiceDB();

	private:
		Database<Member> memberDB;
		Database<Provider> providerDB;
		Database<Service> serviceDB;
};

#endif // DIRECTORYMANAGER_H
