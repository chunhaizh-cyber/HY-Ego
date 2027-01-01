#pragma once

#include <CppUnitTest.h>

namespace DataL1 {
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(Verification) {
public:
    TEST_METHOD(DecimalCode);
    TEST_METHOD(Encoding);
    TEST_METHOD(Local);
    TEST_METHOD(Concurrent);
    TEST_METHOD(Limits);
    TEST_METHOD(Create);
    TEST_METHOD(Reopen);
    TEST_METHOD(Verify);
    TEST_METHOD(Interleave);
    TEST_METHOD(AfterClose);
    TEST_METHOD(Scaling);
    TEST_METHOD(Million);
    TEST_METHOD(Capacity);
    TEST_METHOD(ColdRead);
    TEST_METHOD(Pressure);
    TEST_METHOD(GroupWrite);
    TEST_METHOD(Ledger);
    TEST_METHOD(SteadyInput);
    TEST_METHOD(SteadyReplay);
    TEST_METHOD(Cutoff);
    TEST_METHOD(ResumeTail);
    TEST_METHOD(SealMedia);
    TEST_METHOD(RejectMedia);
    TEST_METHOD(Exhaust);
    TEST_METHOD(CycleWrite);
    TEST_METHOD(AfterRotate);
    TEST_METHOD(SparseWindow);
    TEST_METHOD(BootPending);
    TEST_METHOD(PendingDenied);
    TEST_METHOD(SmallArchive);
    TEST_METHOD(MinimumFrames);
    TEST_METHOD(ReferenceBudget);
    TEST_METHOD(CrossScope);
    TEST_METHOD(MigrationRace);
    TEST_METHOD(Locality);
    TEST_METHOD(EntryStore);
    TEST_METHOD(EntryRecover);
    TEST_METHOD(IndexedValues);
    TEST_METHOD(IndexedRace);
    TEST_METHOD(IndexedCost);
};
}
