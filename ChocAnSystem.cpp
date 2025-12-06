// ChocAnSystem.cpp

#include "../include/ChocAnSystem.h"

// Entire ChocAn System
ChocAnSystem::ChocAnSystem()
{
    // inject dependencies
    termD.setAuthManager(&authM);
    termD.setDirectoryManager(&dirM);
	termD.setAcctManager(&acctM);
    termD.setServiceRecorder(&(acctM.servR)); // my brain is fried
    termD.setReportGenerator(&(acctM.repG)); // so idk if -> would apply here

    // set service recorder databases
    acctM.servR.setMemberDB(dirM.getMemberDBPtr());
    acctM.servR.setProviderDB(dirM.getProviderDBPtr());
    acctM.servR.setServiceDB(dirM.getServiceDBPtr());

    // set auth manager data
    authM.setMemberDB(dirM.getMemberDBPtr());
    authM.setProviderDB(dirM.getProviderDBPtr());
    authM.setServiceDB(dirM.getServiceDBPtr());
}

ChocAnSystem::~ChocAnSystem()
{
}
