// AuthManager.h

#ifndef AUTH_MANAGER_H
#define AUTH_MANAGER_H

#include <string>
#include "../include/DataModels.h"

using namespace std;

enum class Role {Provider, Manager, Operator, Unknown};

struct User 
{
	User(const string&, Role);
	string get_id() const;
	Role get_role() const;
	private:
		string id;
		Role role;
};

struct AuthManager
{
	AuthManager();
	~AuthManager();
	AuthManager(Database<Provider>*, Database<Member>*);
	bool verify_member(const string&, Member*&);
	Role authenticate(const string&);
	void setMemberDB(Database<Member>*);
	void setProviderDB(Database<Provider>*);
	void setServiceDB(Database<Service>*);
	private:
		Database<Provider>* providerDB;
		Database<Member>* memberDB;
		Database<Service>* serviceDB;
};

#endif // AUTH_MANAGER_H
