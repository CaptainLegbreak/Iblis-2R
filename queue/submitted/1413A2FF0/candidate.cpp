extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_00000001413A2FF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Table_1413A2CB0 { char _unk0x00[0x20]; };
struct Map_1413A2EA0 { char _unk0x00[0x20]; };
void sub_00000001413A2CB0(Table_1413A2CB0* pTable);   // 0x00000001413A2CB0
void sub_00000001413A2EA0(Map_1413A2EA0* pMap);   // 0x00000001413A2EA0

struct Object_1413A2FF0
{
    char _unk0x00[0x10];
    void* pShared;                          // 0x10
    RefCount_00000001413A2FF0* pRep;        // 0x18
    char _unk0x20[0x08];
    Map_1413A2EA0 tMap;                     // 0x28
    Table_1413A2CB0 tFirst;                 // 0x48
    Table_1413A2CB0 tSecond;                // 0x68
};

// Destroys the members in reverse order, then drops the shared reference at +0x10.
// 0x00000001413A2FF0
void sub_00000001413A2FF0(Object_1413A2FF0* pThis)
{
    sub_00000001413A2CB0(&pThis->tSecond);
    sub_00000001413A2CB0(&pThis->tFirst);
    sub_00000001413A2EA0(&pThis->tMap);
    RefCount_00000001413A2FF0* pRep = pThis->pRep;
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
