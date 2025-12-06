// DataModels.cpp

#include "../include/DataModels.h"
#include "DataModels.h"

// ~MEMBER IMPLEMENTATION~
//default constructor
Member::Member() : name(""), address(""), city(""), state(""), zip(""), id(""), status("")
{
}

Member::Member(const string& name, const string& address, const string& city,
				const string& state, const string& zip, const string& id,
				const string& status) : name(name), address(address), city(city),
				state(state), zip(zip), id(id), status(status)
{
}

// destructor
Member::~Member()
{
}

//returns id
string Member::get_id() const
{
	return id;
}

string Member::get_name() const
{
	return name;
}

string Member::get_address() const
{
	return address;
}

string Member::get_city() const
{
	return city;
}

string Member::get_state() const
{
	return state;
}

string Member::get_zip() const
{
	return zip;
}

string Member::get_status() const
{
	return status;
}

// ~PROVIDER IMPLEMENTATION~
// default constructor
Provider::Provider() : name(""), address(""), city(""), state(""), zip(""), id("")
{
}

// copy constructor
Provider::Provider(const string& name, const string& address, const string& city,
					const string& state, const string& zip, const string& id): name(name),
					address(address), city(city), state(state), zip(zip), id(id)
{
}


// destructor
Provider::~Provider()
{
}

//returns id
string Provider::get_id() const
{
	return id;
}

string Provider::get_name() const
{
	return name;
}

string Provider::get_address() const
{
	return address;
}

string Provider::get_state() const
{
	return state;
}

string Provider::get_zip() const
{
	return zip;
}

string Provider::get_city() const
{
	return city;
}

// ~SERVICE IMPLEMENTATION~
//default constructor
Service::Service() : name(""), desc(""), id("")
{
}

Service::Service(const string& name, const string& desc, const string& id, double fee):
				name(name), desc(desc), id(id), fee(fee)
{
}

string Service::get_name() const
{
	return name;
}

string Service::get_desc() const
{
	return desc;
}

string Service::get_id() const
{
	return id;
}

double Service::get_fee() const
{
    return fee;
}
