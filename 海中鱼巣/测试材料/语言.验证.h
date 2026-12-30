#pragma once
#include <CppUnitTest.h>

namespace DataL2 {
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(Languages) {
public:
    TEST_METHOD(LanguageDirectoryInput);
    TEST_METHOD(LanguageDirectoryRecovery);
    TEST_METHOD(WindowDefinitionsInput);
    TEST_METHOD(WindowDefinitionsRecovery);
    TEST_METHOD(MeasureTermsInput);
    TEST_METHOD(MeasureTermsRecovery);
    TEST_METHOD(StructuredSeedInput);
    TEST_METHOD(StructuredSeedRecovery);
    TEST_METHOD(MeasureSeedInput);
    TEST_METHOD(MeasureSeedRecovery);
    TEST_METHOD(AssemblyNamesInput);
    TEST_METHOD(AssemblyNamesRecovery);
    TEST_METHOD(WordArgumentInput);
    TEST_METHOD(WordArgumentRecovery);
    TEST_METHOD(PronounDefinitionInput);
    TEST_METHOD(PronounDefinitionRecovery);
    TEST_METHOD(PronounNameInput);
    TEST_METHOD(PronounNameRecovery);
    TEST_METHOD(NamedFeatureInput);
    TEST_METHOD(NamedFeatureRecovery);
    TEST_METHOD(AliasCycleInput);
    TEST_METHOD(AliasCycleRecovery);
    TEST_METHOD(TypedNameInput);
    TEST_METHOD(TypedNameRecovery);
    TEST_METHOD(SentenceEvidenceInput);
    TEST_METHOD(SentenceEvidenceRecovery);
    TEST_METHOD(FragmentWordInput);
    TEST_METHOD(FragmentWordRecovery);
    TEST_METHOD(NameSourceInput);
    TEST_METHOD(NameSourceRecovery);
    TEST_METHOD(WordDomainInput);
    TEST_METHOD(WordDomainRecovery);
    TEST_METHOD(ClausePairsInput);
    TEST_METHOD(ClausePairsRecovery);
    TEST_METHOD(BinaryModesInput);
    TEST_METHOD(BinaryModesRecovery);
    TEST_METHOD(RoleRulesInput);
    TEST_METHOD(RoleRulesRecovery);
    TEST_METHOD(KnowledgeIndexInput);
    TEST_METHOD(KnowledgeIndexRecovery);
    TEST_METHOD(GrammarGroupInput);
    TEST_METHOD(GrammarGroupRecovery);
    TEST_METHOD(ParseBoundary);
    TEST_METHOD(SentenceInput);
    TEST_METHOD(SentenceRecovery);
    TEST_METHOD(ArticleInput);
    TEST_METHOD(ArticleRecovery);
    TEST_METHOD(StateEndpoints);
    TEST_METHOD(RootRecovery);
    TEST_METHOD(WordBinding);
    TEST_METHOD(WordReload);
    TEST_METHOD(RegisterEvidence);
    TEST_METHOD(RecoverEvidence);
};
}
