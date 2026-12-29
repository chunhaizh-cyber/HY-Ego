#pragma once
#include <CppUnitTest.h>

namespace DataL2 {
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(Verification) {
public:
    TEST_METHOD(Create);
    TEST_METHOD(Reopen);
};
}
