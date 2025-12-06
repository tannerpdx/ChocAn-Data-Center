#include <cassert>
#include <iostream>
#include "../include/AuthManager.h"
#include "../include/DataModels.h"

using namespace std;

void run_tests() {
    Database<Provider> providerDB;
    Database<Member> memberDB;

    //test entries
    //Dr. Laura Miles|321 Health Dr|Portland|OR|97201|200000001
    Provider validProvider("Dr. Laura Miles", "321 Health Dr", "Portland", "OR", "97201", "200000001");
    //Eva White|202 Sugar Ln|Austin|TX|73301|100000005
    Member validMember("Eva White", "202 Sugar Ln", "Austin", "TX", "73301", "100000005", "Valid");

    providerDB.saveEntry(&validProvider);
    memberDB.saveEntry(&validMember);

    //create AuthManager
    AuthManager auth;
    auth.setProviderDB(&providerDB);
    auth.setMemberDB(&memberDB);


    //valid provider
    assert(auth.authenticate("666666666") == Role::Provider);
    cout << "Test Passed: authenticate valid provider\n";

    //valid member
    assert(auth.authenticate("100000005") == Role::Operator);
    cout << "Test Passed: authenticate valid member\n";

    //invalid id
    assert(auth.authenticate("100000009") == Role::Unknown);
    cout << "Test Passed: authenticate invalid ID\n";

    Member* found = nullptr;
    assert(auth.verify_member("100000005", found));
    assert(found != nullptr);
    assert(found->get_id() == "100000005");
    cout << "Test Passed: verify_member valid\n";

    Member* notFound = nullptr;
    assert(!auth.verify_member("DOESNOTEXIST", notFound));
    assert(notFound == nullptr);
    cout << "Test Passed: verify_member invalid\n";
}

int main1() {
    run_tests();
    cout << "All tests passed.\n";
    return 0;
}
