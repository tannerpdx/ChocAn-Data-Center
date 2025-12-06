// DirectoryManager.cpp

#include "../include/DirectoryManager.h"
#include "DirectoryManager.h"

// Directory Manager Implementation
DirManager::DirManager()
{
}

DirManager::~DirManager()
{
}

// load members
bool DirManager::loadMembers(const string & path)
{
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Could not open member file: " << path << endl;
        return false;
    }

    return memberDB.readFromDisk(&file);
}

Database<Member> *DirManager::getMemberDBPtr()
{
    return &memberDB;
}

// load providers
bool DirManager::loadProviders(const string& path)
{
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Could not open provider file: " << path << endl;
        return false;
    }

    return providerDB.readFromDisk(&file);
}

Database<Provider>* DirManager::getProviderDBPtr()
{
    return &providerDB;
}

// load services
bool DirManager::loadServices(const string & path)
{
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Could not open member file: " << path << endl;
        return false;
    }

    return serviceDB.readFromDisk(&file);
}

Database<Service> *DirManager::getServiceDBPtr()
{
    return &serviceDB;
}

// get service by code
Service *DirManager::getServiceByCode(const string & serviceCode)
{
    return serviceDB.findId(serviceCode);
}

bool DirManager::saveAll()
{
    bool success = true;
    success &= memberDB.saveToFile("data/members.txt");
    success &= providerDB.saveToFile("data/providers.txt");
    success &= serviceDB.saveToFile("data/services.txt");
    return success;
}

const Database<Member>& DirManager::getMemberDB()
{
	return memberDB;
}

const Database<Provider>& DirManager::getProviderDB()
{
	return providerDB;
}

const Database<Service>& DirManager::getServiceDB()
{
	return serviceDB;
}
