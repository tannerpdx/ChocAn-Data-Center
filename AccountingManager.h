// AccountingManager.h

#ifndef ACCOUNTINGMANAGER_H
#define ACCOUNTINGMANAGER_H

#include "../include/DataModels.h"
#include "../include/ReportGenerator.h"
#include "../include/ServiceRecorder.h"
#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

struct AcctManager // accounting manager
{
	AcctManager();
	~AcctManager();

	// making these public because why not
	ReportGenerator repG;
	ServiceRecorder servR;
};

#endif // ACCOUNTINGMANAGER_H
