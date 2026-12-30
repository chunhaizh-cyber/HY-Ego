#pragma once
#include <CppUnitTest.h>

namespace DataL2 {
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(Concepts) {
public:
    TEST_METHOD(ReferenceTypesInput);
    TEST_METHOD(ReferenceTypesRecovery);
    TEST_METHOD(GovernedInput);
    TEST_METHOD(GovernedRecovery);
    TEST_METHOD(ChangeDefinitionInput);
    TEST_METHOD(ChangeDefinitionRecovery);
    TEST_METHOD(DomainSplitInput);
    TEST_METHOD(DomainSplitRecovery);
    TEST_METHOD(DemandScopeInput);
    TEST_METHOD(DemandScopeRecovery);
    TEST_METHOD(RealMemberInput);
    TEST_METHOD(RealMemberRecovery);
    TEST_METHOD(TextDomainInput);
    TEST_METHOD(TextDomainRecovery);
    TEST_METHOD(ScalarScopeInput);
    TEST_METHOD(ScalarScopeRecovery);
    TEST_METHOD(CompleteMethodInput);
    TEST_METHOD(CompleteMethodRecovery);
    TEST_METHOD(RegistryKeyInput);
    TEST_METHOD(RegistryKeyRecovery);
    TEST_METHOD(QuestionConceptInput);
    TEST_METHOD(QuestionConceptRecovery);
    TEST_METHOD(InnateGraphInput);
    TEST_METHOD(InnateGraphRecovery);
    TEST_METHOD(EarlyBindingInput);
    TEST_METHOD(EarlyBindingRecovery);
    TEST_METHOD(MaterialScopesInput);
    TEST_METHOD(MaterialScopesRecovery);
    TEST_METHOD(StartupReferencesInput);
    TEST_METHOD(StartupReferencesRecovery);
    TEST_METHOD(TargetBindingInput);
    TEST_METHOD(TargetBindingRecovery);
    TEST_METHOD(GovernanceScalarInput);
    TEST_METHOD(GovernanceScalarRecovery);
    TEST_METHOD(FeatureHistoryInput);
    TEST_METHOD(FeatureHistoryRecovery);
    TEST_METHOD(CurrentFeatureInput);
    TEST_METHOD(CurrentFeatureRecovery);
    TEST_METHOD(CompoundInput);
    TEST_METHOD(CompoundRecovery);
    TEST_METHOD(PeriodInput);
    TEST_METHOD(PeriodRecovery);
    TEST_METHOD(MultiInput);
    TEST_METHOD(MultiRecovery);
    TEST_METHOD(CountOccurrence);
    TEST_METHOD(CountRecovery);
    TEST_METHOD(CauseInput);
    TEST_METHOD(CauseRecovery);
    TEST_METHOD(SharedOccurrence);
    TEST_METHOD(OccurrenceInput);
    TEST_METHOD(RoundChainInput);
    TEST_METHOD(RoundChainRecovery);
    TEST_METHOD(LocalChange);
    TEST_METHOD(LocalRecovery);
    TEST_METHOD(ExactColors);
    TEST_METHOD(ColorRecovery);
    TEST_METHOD(TypedDomains);
    TEST_METHOD(DomainRecovery);
    TEST_METHOD(Roots);
    TEST_METHOD(Restored);
};
}
