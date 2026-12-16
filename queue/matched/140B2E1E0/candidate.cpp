// 0x0000000140B2E1E0  walks a run of groups: for each, hands every member's target its argument through the
// target's fifth virtual slot, then hands the group's own target the group's member array the same way.

struct Target_140B2E1E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Notify(void* pArg);   // 0x20
};

struct Callback_140B2E1E0
{
    Target_140B2E1E0* pTarget;   // 0x00
    void* pArg;                  // 0x08
};

struct Member_140B2E1E0
{
    char unk0x00[0x18];
    Callback_140B2E1E0 tCallback;   // 0x18
    char unk0x28[0x08];
};

struct Group_140B2E1E0
{
    Target_140B2E1E0* pTarget;    // 0x00
    Member_140B2E1E0* pMembers;   // 0x08
    unsigned int nMembers;        // 0x10
};

// 0x0000000140B2E1E0
void sub_0000000140B2E1E0(Group_140B2E1E0* pGroups, unsigned int nGroups)
{
    for (unsigned int i = 0; i < nGroups; ++i)
    {
        Group_140B2E1E0* pGroup = &pGroups[i];
        unsigned int nMembers = pGroup->nMembers;
        Member_140B2E1E0* pMembers = pGroup->pMembers;
        for (unsigned int j = 0; j < nMembers; ++j)
        {
            Callback_140B2E1E0* pCallback = &pMembers[j].tCallback;
            pCallback->pTarget->Notify(pCallback->pArg);
        }
        pGroup->pTarget->Notify(pGroup->pMembers);
    }
}
