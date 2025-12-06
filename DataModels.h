// DataModels.h
// This file contains the interfaces for the core data models

#ifndef DATAMODELS_H
#define DATAMODELS_H

#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <sstream>
#include <iomanip>

using namespace std; 
#define NAME_LEN 256 // also used for addresses and city names
#define STATE_LEN 2
#define ZIP_LEN 5
#define ID_LEN 9
#define SERV_LEN 32 // max length for name of service
#define SERV_DESC 256
#define SERV_CODE 6

// Database stuff ------------------------------
struct Member
{
	Member();
	Member(const string&, const string&, const string&, const string&, const string&,
		const string&, const string&);
	~Member();
	string get_id() const;
	string get_address() const;
	string get_name() const;
	string get_city() const;
	string get_state() const;
	string get_zip() const;
	string get_status() const;
	
	private:
		string name;
		string address;
		string city;
		string state;
		string zip;
		string id;
		string status;
};

/* STREAM OPERATORS FOR MEMBER */
// input operator >>
inline istream& operator>>(istream& in, Member& member)
{
    string line;
    if (!getline(in, line)) return in;

    stringstream ss(line);
    string name, address, city, state, zip, id, status;

    getline(ss, name, '|');
    getline(ss, address, '|');
    getline(ss, city, '|');
    getline(ss, state, '|');
    getline(ss, zip, '|');
    getline(ss, id, '|');
	getline(ss, status, '|');

    member = Member(name, address, city, state, zip, id, status);
    return in;
}

// Output operator <<
inline ostream& operator<<(ostream& out, const Member& member)
{
    out << member.get_name() << '|'
        << member.get_address() << '|'
        << member.get_city() << '|'
        << member.get_state() << '|'
        << member.get_zip() << '|'
        << member.get_id();
    return out;
}

struct Provider
{
	Provider();
	Provider(const string&, const string&, const string&, const string&, const string&,
		const string&);
	~Provider();
	string get_id() const;
	string get_address() const;
	string get_name() const;
	string get_state() const;
	string get_zip() const;
	string get_city() const;
	private:
		string name;
		string address;
		string city;
		string state;
		string zip;
		string id;
};

/* STREAM OPERATORS FOR PROVIDER */
// input operator >>
inline istream& operator>>(istream& in, Provider& provider)
{
    string line;
    if (!getline(in, line)) return in;

    stringstream ss(line);
    string name, address, city, state, zip, id;

    getline(ss, name, '|');
    getline(ss, address, '|');
    getline(ss, city, '|');
    getline(ss, state, '|');
    getline(ss, zip, '|');
    getline(ss, id, '|');

    provider = Provider(name, address, city, state, zip, id);
    return in;
}

// output operator <<
inline ostream& operator<<(ostream& out, const Provider& provider)
{
    out << provider.get_name() << '|'
        << provider.get_address() << '|'
        << provider.get_city() << '|'
        << provider.get_state() << '|'
        << provider.get_zip() << '|'
        << provider.get_id();
    return out;
}

struct Service
{
	Service();
	Service(const string& name, const string& desc, const string& id, double fee);
	string get_name() const;
	string get_desc() const;
	string get_id() const;
	double get_fee() const;
	private:
		string name;
		string desc;
		string id;
		double fee = 0.0;
};

/* STREAM OPERATORS FOR SERVICE*/
// input stream >>
inline istream& operator>>(istream& in, Service& service)
{
    string line;
    if (!getline(in, line)) return in;

    stringstream ss(line);
    string name, id, feeStr;
    double fee = 0.0;

    getline(ss, name, '|');
    getline(ss, id, '|');
    getline(ss, feeStr, '|');
    fee = stod(feeStr); // convert string to double

    service = Service(name, "", id, fee);
    return in;
}

// output stream <<
inline ostream& operator<<(ostream& out, const Service& service)
{
    out << service.get_name() << '|'
        << service.get_id() << '|'
        << fixed << setprecision(2) << service.get_fee();
    return out;
}

// service record
struct ServiceRecord {
    string timestamp;       // when recorded (e.g., "06-03-2025 14:12:00")
    string dateOfService;   // MM-DD-YYYY
    string providerId;
    string providerName;
    string memberId;
    string memberName;
    string serviceCode;
    string serviceName;
    string comments;
    double fee;
};

/* DATABASE TEMPLATE */
template <typename ENTRY_TYPE> struct Database
{
	Database();
	bool readFromDisk(ifstream*); // reads entire file from disk
	bool saveEntry(ENTRY_TYPE*); // saves entry to program memory
	bool overwrite(ofstream*); // rewrites entire file, backs up old version
	bool removeEntry(ENTRY_TYPE*); // removes entry from program memory
	const vector<ENTRY_TYPE>& getData() const;
	bool saveToFile(const string&);
	ENTRY_TYPE* findId(const string&);
	private:
		vector<ENTRY_TYPE> data; // data itself, not pointers (use &)
};

//database implementation
template <typename ENTRY_TYPE>
Database<ENTRY_TYPE>::Database() 
{
}

// find ID
template <typename ENTRY_TYPE>
ENTRY_TYPE* Database<ENTRY_TYPE>::findId(const string& id)
{
	for(auto& item: data)
		if(item.get_id() == id) //returns address of matching item
			return &item;
	//otherwise no match
	return nullptr;
}

// read from disk
template <typename ENTRY_TYPE>
bool Database<ENTRY_TYPE>::readFromDisk(ifstream* file)
{
	if(!file || !file->is_open())
	{
		cerr << "Error: File stream is not open.\n";
		return false;
	}
	ENTRY_TYPE temp;
	while(*file >> temp)
		data.push_back(temp);

	return true;
}

// save entry
template <typename ENTRY_TYPE>
bool Database<ENTRY_TYPE>::saveEntry(ENTRY_TYPE* entry)
{
	data.push_back(*entry);
	return true;
}

// overwrite
template <typename ENTRY_TYPE>
bool Database<ENTRY_TYPE>::overwrite(ofstream* file)
{
	if(!file || !file->is_open())
	{
		cerr << "Error: File stream is not open.\n";
		return false;
	}
	for(const auto& entry: data)
		*file << entry << endl;
	return true;
}

// remove entry
template <typename ENTRY_TYPE>
bool Database<ENTRY_TYPE>::removeEntry(ENTRY_TYPE* entry)
{
	// find the entry with matching ID
	for (auto entryPos = data.begin(); entryPos != data.end(); ++entryPos)
	{
		if (entryPos->get_id() == entry->get_id())
		{
			data.erase(entryPos);	// remove the matching entry
			return true;
		}
	}
	// no matching entry found
	return false;
}

// get data
template <typename ENTRY_TYPE>
const vector<ENTRY_TYPE>& Database<ENTRY_TYPE>::getData() const 
{
	return data;
}

// save to file
template <typename ENTRY_TYPE>
bool Database<ENTRY_TYPE>::saveToFile(const string& filename)
{
	ofstream outFile(filename);
	if(!outFile.is_open())
	{
		cerr << "Error! Unable to open file" << filename << endl;
		return false;
	}
	bool result = overwrite(&outFile);
	outFile.close();
	return result;
	//return true;
}

#endif // DATAMODELS_H
