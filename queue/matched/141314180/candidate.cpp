extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_0000000141314180
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Map_141313E40 { char _unk0x00[0x20]; };
struct Map_141314030 { char _unk0x00[0x20]; };
void sub_0000000141313E40(Map_141313E40* pMap);   // 0x0000000141313E40
void sub_0000000141314030(Map_141314030* pMap);   // 0x0000000141314030

struct Object_141314180
{
    char _unk0x00[0x10];
    void* pShared;                          // 0x10
    RefCount_0000000141314180* pRep;        // 0x18
    char _unk0x20[0x08];
    Map_141314030 tMap;                     // 0x28
    Map_141313E40 tFirst;                 // 0x48
    Map_141313E40 tSecond;                // 0x68
};

// Destroys the members in reverse order, then drops the shared reference at +0x10.
// 0x0000000141314180
void sub_0000000141314180(Object_141314180* pThis)
{
    sub_0000000141313E40(&pThis->tSecond);
    sub_0000000141313E40(&pThis->tFirst);
    sub_0000000141314030(&pThis->tMap);
    RefCount_0000000141314180* pRep = pThis->pRep;
    if (pRep)
    {
        if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
}
