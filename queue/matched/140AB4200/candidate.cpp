// 0x0000000140AB4200  walks a run of groups: for each, hands every member's target its argument through the
// target's fifth virtual slot, then hands the group's own target the group's member array the same way.

struct Target_140AB4200
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Notify(void* pArg);   // 0x20
};

struct Callback_140AB4200
{
    Target_140AB4200* pTarget;   // 0x00
    void* pArg;                  // 0x08
};

struct Member_140AB4200
{
    char unk0x00[0x18];
    Callback_140AB4200 tCallback;   // 0x18
    char unk0x28[0x08];
};

struct Group_140AB4200
{
    Target_140AB4200* pTarget;    // 0x00
    Member_140AB4200* pMembers;   // 0x08
    unsigned int nMembers;        // 0x10
};

// 0x0000000140AB4200
void sub_0000000140AB4200(Group_140AB4200* pGroups, unsigned int nGroups)
{
    for (unsigned int i = 0; i < nGroups; ++i)
    {
        Group_140AB4200* pGroup = &pGroups[i];
        unsigned int nMembers = pGroup->nMembers;
        Member_140AB4200* pMembers = pGroup->pMembers;
        for (unsigned int j = 0; j < nMembers; ++j)
        {
            Callback_140AB4200* pCallback = &pMembers[j].tCallback;
            pCallback->pTarget->Notify(pCallback->pArg);
        }
        pGroup->pTarget->Notify(pGroup->pMembers);
    }
}
