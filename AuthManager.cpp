// AuthManager.cpp

#include "../include/AuthManager.h"
#include "AuthManager.h"

//default constructor
AuthManager::AuthManager(): providerDB(nullptr), memberDB(nullptr)
{
}

//destructor
AuthManager::~AuthManager()
{
}

//copy constructor 
AuthManager::AuthManager(Database<Provider>* db, Database<Member>* DB): providerDB(db),
						memberDB(DB)
{
}

Role AuthManager::authenticate(const string& id)
{
	for (const Provider& p : providerDB->getData())
		if(p.get_id() == id)
			return Role::Provider;
	return Role::Unknown;
}

// set member database
void AuthManager::setMemberDB(Database<Member> * db)
{
	memberDB = db;
}

// set providers database
void AuthManager::setProviderDB(Database<Provider> * db)
{
	providerDB = db;
}

// set service database
void AuthManager::setServiceDB(Database<Service> * db)
{
	serviceDB = db;
}

bool AuthManager::verify_member(const string &memberId, Member *&outMember)
{
   if(!memberDB) return false;
   // Member* member = memberDB->findId(memberId);
   outMember = memberDB->findId(memberId);
   return outMember != nullptr; //returns pointer or nullptr
}

//User Implementation
User::User(const string& user_id, Role user_role): id(user_id), role(user_role)
{
}

string User::get_id() const
{
	return id;
}

Role User::get_role() const
{
	return role;
}
