// ReportGenerator.cpp

#include "../include/ReportGenerator.h"
#include "ReportGenerator.h"

// constructor
ReportGenerator::ReportGenerator()
{
}

// write member report
bool ReportGenerator::writeMemberReport(const Member& member,
										const vector<ServiceRecord>& records,
										const string& output)
{
    string filename = output + "/" + generateMemberReportFilename(member);
    stringstream content;
    content << "Member Report\n";
    content << "Name: " << member.get_name() << endl;
    content << "ID: " << member.get_id() << endl;
    content << "Address: " << formatMemberAddress(member) << "\n";
    for (const auto& record : records) {
        if (record.memberId == member.get_id()) {
            content << "Service: " << record.serviceName << endl;
            content << "Date of Service: " << record.dateOfService << endl;
            content << "Service Code: " << record.serviceCode << endl << endl;
        }
    }
    return writeToFile(filename, content.str());
}

// write provider report
bool ReportGenerator::writeProviderReport(const Provider& provider,
										const Database<Service>& services,
										const string& output)
{
    string filename = output + "/" + generateProviderReportFilename(provider);
    stringstream content;
    content << "Provider Report\n";
    content << "Name: " << provider.get_name() << endl;
    content << "ID: " << provider.get_id() << endl;
    content << "Address: " << formatProviderAddress(provider) << endl;
    for (const auto& service : services.getData())
    {
        content << "Service: " << service.get_name() << endl;
        content << "Description: " << service.get_desc() << endl;
        content << "Service Code: " << service.get_id() << endl << endl;
    }
    return writeToFile(filename, content.str());
}

// wrtie manager report
bool ReportGenerator::writeManagerSummaryReport(const Database<Provider>& providers,
												const string& output)
{
    string filename = output + "/Manager Summary Report.txt";
    stringstream content;
    content << "Manager Summary Report" << endl;
    for(const auto& provider: providers.getData())
    {
        content << "Provider Name: " << provider.get_name() << endl;
        content << "Provider ID: " << provider.get_id() << endl;
    }
    return writeToFile(filename, content.str());
}

// write provider directory
bool ReportGenerator::writeProviderDirectory(const Database<Service>& services,
											const string& output)
{
    string filename = output + "Provider Directory";
    stringstream content;
    content << "Provider Directory" << endl;
    for (const auto& service : services.getData())
    {
        content << "Service Name: " << service.get_name() << endl;
        content << "Service Code: " << service.get_id() << endl;
        content << "Description: " << service.get_desc() << endl << endl;

    }
    return writeToFile(filename, content.str());
}

// write EFT data
bool ReportGenerator::writeEFTData(const Provider& provider, double total,
									const string& output)
{
    string filename = output + "/EFT Data" + provider.get_id() + ".txt";
    stringstream content;
    content << "EFT Data" << endl;
    content << "Provider Name: " << provider.get_name() << endl;
    content << "Provider ID: " << provider.get_id() << endl;
    content << "Total Fee: " << formatCurrency(total) << endl;
    return writeToFile(filename, content.str());
}

// make memeber report filename
string ReportGenerator::generateMemberReportFilename(const Member& member)
{
    return "MemberReport" + member.get_id() + ".txt";
}

// make provider report filename
string ReportGenerator::generateProviderReportFilename(const Provider& provider)
{
    return "ProviderReport" + provider.get_id() + ".txt";
}

// format date
string ReportGenerator::formatDate(const string& date)
{
    return date;
}

// format currency
string ReportGenerator::formatCurrency(double total)
{
    stringstream amount;
    amount << fixed << setprecision(2) << "$" << total;
    return amount.str();
}

// format member address
string ReportGenerator::formatMemberAddress(const Member& member)
{
    return member.get_address() + ", " + member.get_city() + ", " + member.get_state()
		+ ", " + member.get_zip();
}

// format provider address
string ReportGenerator::formatProviderAddress(const Provider& provider)
{
    return provider.get_address() + ", " + provider.get_city() + ", "
		+ provider.get_state() + ", " + provider.get_zip();
}

// write to file helper
bool ReportGenerator::writeToFile(const string& filePath, const string& content)
{
    ofstream outFile(filePath);
    if(!outFile.is_open())
        return false;

    outFile << content;
    outFile.close();
    return true;
}

bool ReportGenerator::writeAllReports(const Database<Provider>& providerDB,
									const Database<Member>& memberDB,
									const vector<ServiceRecord>& services,
									const string& output)
{
    bool success = true;
/*
    ofstream eftFile(output + "/EFT_Report.txt");
    if(!eftFile.is_open())
    {
        cerr << "Failed to open EFT file." << endl;
        return false;
    }

    //provider report and EFT
    for(const auto& provider : providerDB.getData())
    {
        int totalFee {0};
        int serviceCount {0};

        for(const auto& record: services)
        {
            if(record.providerId == provider.get_id())
            {
                totalFee += record.fee;
                serviceCount++;
            }
        }
        //error checking
        if(serviceCount > 0)
        {
            if(!writeProviderReport(provider, services, output))
            {
                cerr << "Failed to create report for provider: " << provider.get_id()
					<< endl;
                success = false;
            }

            eftFile << provider.get_name() << " ID: " << provider.get_id() << " Amount: $"
				<< totalFee << endl;
        }
    }
    //member reports
    for(const auto& member : memberDB.getData())
    {   //error checking
        if(!writeMemberReport(member, services, output))
        {
            cerr << "Failed to create report for member: " << member.get_id() << endl;
            success = false;
        }
    }
    eftFile.close();
    */
	return success;
}
