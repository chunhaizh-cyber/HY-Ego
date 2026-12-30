#pragma once
#include <CppUnitTest.h>

namespace DataL2 {
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(Scenes) {
public:
    TEST_METHOD(StartupHeadsInput);
    TEST_METHOD(StartupHeadsRecovery);
    TEST_METHOD(ServiceClassInput);
    TEST_METHOD(ServiceClassRecovery);
    TEST_METHOD(WindowPairInput);
    TEST_METHOD(WindowPairRecovery);
    TEST_METHOD(AuthorityInput);
    TEST_METHOD(AuthorityRecovery);
    TEST_METHOD(MethodFactsInput);
    TEST_METHOD(MethodFactsRecovery);
    TEST_METHOD(JointCatalogInput);
    TEST_METHOD(JointCatalogRecovery);
    TEST_METHOD(CoreHeadsInput);
    TEST_METHOD(CoreHeadsRecovery);
    TEST_METHOD(SceneHeadInput);
    TEST_METHOD(SceneHeadRecovery);
    TEST_METHOD(InterActorInput);
    TEST_METHOD(InterActorRecovery);
    TEST_METHOD(ServiceChildInput);
    TEST_METHOD(ServiceChildRecovery);
    TEST_METHOD(AskHeadsInput);
    TEST_METHOD(AskHeadsRecovery);
    TEST_METHOD(DemandRootsInput);
    TEST_METHOD(DemandRootsRecovery);
    TEST_METHOD(PeerSetsInput);
    TEST_METHOD(PeerSetsRecovery);
    TEST_METHOD(SelfRootsInput);
    TEST_METHOD(SelfRootsRecovery);
    TEST_METHOD(EntryRootsInput);
    TEST_METHOD(EntryRootsRecovery);
    TEST_METHOD(PeripheralStoredInput);
    TEST_METHOD(PeripheralStoredRecovery);
    TEST_METHOD(PeripheralTargetsInput);
    TEST_METHOD(PeripheralTargetsRecovery);
    TEST_METHOD(DynamicLinksInput);
    TEST_METHOD(DynamicLinksRecovery);
    TEST_METHOD(GovernanceInput);
    TEST_METHOD(GovernanceRecovery);
    TEST_METHOD(DetachInput);
    TEST_METHOD(DetachRecovery);
    TEST_METHOD(ScopeGraphInput);
    TEST_METHOD(ScopeGraphRecovery);
    TEST_METHOD(MessageGraphInput);
    TEST_METHOD(MessageGraphRecovery);
    TEST_METHOD(JoinedGraphInput);
    TEST_METHOD(JoinedGraphRecovery);
    TEST_METHOD(DomainGraphInput);
    TEST_METHOD(DomainGraphRecovery);
    TEST_METHOD(TaskMethodInput);
    TEST_METHOD(TaskMethodRecovery);
    TEST_METHOD(ActionCauseInput);
    TEST_METHOD(ActionCauseRecovery);
    TEST_METHOD(RangeSetInput);
    TEST_METHOD(RangeSetRecovery);
    TEST_METHOD(ContractInput);
    TEST_METHOD(ContractRecovery);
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
