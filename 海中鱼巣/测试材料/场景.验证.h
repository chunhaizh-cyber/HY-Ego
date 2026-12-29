#pragma once
#include <CppUnitTest.h>

namespace DataL2 {
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(Scenes) {
public:
    TEST_METHOD(DefinitionInput);
    TEST_METHOD(DefinitionRecovery);
    TEST_METHOD(WholeInput);
    TEST_METHOD(WholeRecovery);
    TEST_METHOD(MemberInput);
    TEST_METHOD(MemberRecovery);
    TEST_METHOD(BasicChanges);
    TEST_METHOD(AbstractRecovery);
    TEST_METHOD(Worlds);
    TEST_METHOD(Rebind);
    TEST_METHOD(Branches);
    TEST_METHOD(Paths);
    TEST_METHOD(Ownership);
    TEST_METHOD(Projections);
};
}
