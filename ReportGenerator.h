// ReportGenerator.h

#ifndef REPORTGENERATOR_H
#define REPORTGENERATOR_H

#include "../include/DataModels.h"
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <ctime>

using namespace std;

struct ReportGenerator
{
	ReportGenerator();

	// member report
	bool writeMemberReport(const Member&, const vector<ServiceRecord>&, const string&);

	// provider report
	bool writeProviderReport(const Provider&, const Database<Service>&, const string&);

	// manager report
	bool writeManagerSummaryReport(const Database<Provider>&, const string&);

	// provider directroy
	bool writeProviderDirectory(const Database<Service>&, const string&);

	// eft data
	bool writeEFTData(const Provider&, double, const string&);

	bool writeAllReports(const Database<Provider>&, const Database<Member>&,
		const vector<ServiceRecord>&, const string&);

	// utilities
	string generateMemberReportFilename(const Member&);
	string generateProviderReportFilename(const Provider&);

private:
	// helper methods
	string formatDate(const string&);
	string formatCurrency(double);
	string formatMemberAddress(const Member&);
	string formatProviderAddress(const Provider&);

	// file writing
	bool writeToFile(const string&, const string&);
	
};

#endif // REPORTGENERATOR_H
