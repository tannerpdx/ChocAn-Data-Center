// ChocAnSystem.h

#ifndef CHOCANSYSTEM_H
#define CHOCANSYSTEM_H

#include "../include/DataModels.h"
#include "../include/DirectoryManager.h"
#include "../include/AccountingManager.h"
#include "../include/AuthManager.h"
#include "../include/ReportGenerator.h"
#include "../include/ServiceRecorder.h"
#include "../include/TerminalDirector.h"
#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

struct ChocAnSystem // structure for the entire system
{
	ChocAnSystem();
	~ChocAnSystem();

	// since it's the whole system, these should perhaps be public too
	DirManager dirM;
	AcctManager acctM; // contains service recorder and report generator
	AuthManager authM;
	TerminalDirector termD;
};

class NOCHOC : public exception
{
	public:
		const char* what() const noexcept override
		{
			return "Error! Wrong entry.";
		}
};

#endif // CHOCANSYSTEM_H
