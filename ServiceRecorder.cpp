// ServiceRecorder.cpp

#include "../include/ServiceRecorder.h"

// constructor
ServiceRecorder::ServiceRecorder(): providerDB(nullptr), memberDB(nullptr),
		serviceDB(nullptr)
{
	
}

// getter for recorded services
const vector<ServiceRecord>& ServiceRecorder::getRecordedServices() const
{
    return recordedServices;
}

// set up databases
void ServiceRecorder::setMemberDB(Database<Member>* db)
{
    memberDB = db;
}

void ServiceRecorder::setProviderDB(Database<Provider>* db)
{
    providerDB = db;
}

void ServiceRecorder::setServiceDB(Database<Service>* db)
{
    serviceDB = db;
}


// main logic for billing a service
int ServiceRecorder::bill_service(const string& providerId, const string& memberId,
								const string& serviceCode)
{
	if (!validate_provider(providerId)) {
		cout << "Invalid provider number.\n";
		return 1;
	}

	if (!validate_member(memberId)) {
		cout << "Invalid member number.\n";
		return 2;
	}

	if (!validate_service(serviceCode)) {
		cout << "Invalid service code.\n";
		return 3;
	}

	// retrieve data from databases
	Provider* provider = providerDB->findId(providerId);
	Member* member = memberDB->findId(memberId);
	Service* service = serviceDB->findId(serviceCode);

	string dateOfService;
	cout << "Enter date of service (MM-DD-YYYY): ";
	getline(cin, dateOfService);

	string comments;
	cout << "Enter comments (optional, max 100 characters): ";
	getline(cin, comments);
	if(comments.length() > 100)
		comments = comments.substr(0, 100);

	// timestamp
	time_t now = time(nullptr);
	stringstream timestamp;
	tm* local = localtime(&now);
	timestamp << put_time(local, "%m-%d-%Y %H:%M:%S");

	// create and store record
	ServiceRecord record;
	record.timestamp = timestamp.str();
	record.dateOfService = dateOfService;
	record.providerId = provider->get_id();
	record.providerName = provider->get_name();
	record.memberId = member->get_id();
	record.memberName = member->get_name();
	record.serviceCode = service->get_id();
	record.serviceName = service->get_name();
	record.comments = comments;
	record.fee = service->get_fee();

	recordedServices.push_back(record);

	cout << "\nService Record\n";
	cout << "-------------------\n";
	cout << "Date and time recorded: " << record.timestamp << endl;
	cout << "Date of service: " << dateOfService << endl;
	cout << "Provider: " << provider->get_name() << " (ID: " << provider->get_id() << ")\n";
	cout << "Member: " << member->get_name() << " (ID: " << member->get_id() << ")\n";
	cout << "Service: " << service->get_name() << " (Code: " << service->get_id() << ")\n";
	cout << "Fee: $" << fixed << setprecision(2) << service->get_fee() << endl;
	cout << "Comments: " << comments << "\n\n";

	return 0;
}

// validates if the provider ID exists in the provider database
bool ServiceRecorder::validate_provider(const string& providerId)
{
	return providerDB && providerDB->findId(providerId) != nullptr;
}

// validates if the member ID exists in the member database
bool ServiceRecorder::validate_member(const string& memberId)
{
	return memberDB && memberDB->findId(memberId) != nullptr;
}

//validate if the service code exists in the service database
bool ServiceRecorder::validate_service(const string& serviceCode)
{
	return serviceDB && serviceDB->findId(serviceCode) != nullptr;
}
