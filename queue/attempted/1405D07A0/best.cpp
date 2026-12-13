// Releases the member's shared reference at 0x110 (std::shared_ptr control block: destroy the object on the last use,
// delete the block on the last weak count), then hands the member to sub_0000000140066270.
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_00000001405D07A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    // std::_Ref_count_base::_Decref and _Decwref
    void Decref()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            Decwref();
        }
    }

    void Decwref()
    {
        if (_InterlockedDecrement(&nWeaks) == 0)
            DeleteThis();
    }
};

struct Member_00000001405D07A0
{
    unsigned char aUnknown00[0x110];
    RefCount_00000001405D07A0* pRep;        // 0x110
};

struct Object_00000001405D07A0
{
    void* pVtbl;
    Member_00000001405D07A0 tMember;        // 0x08
};

void sub_0000000140066270(Member_00000001405D07A0* pMember);   // 0x0000000140066270

// 0x00000001405D07A0
void sub_00000001405D07A0(Object_00000001405D07A0* pThis)
{
    Member_00000001405D07A0* pMember = &pThis->tMember;
    RefCount_00000001405D07A0* pRep = pMember->pRep;
    if (pRep)
        pRep->Decref();
    sub_0000000140066270(pMember);
}
