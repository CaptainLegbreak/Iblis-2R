extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_00000001409A2FA0;
struct sub_000000014098C520Strc;
void sub_0000000140855A40(Object_00000001409A2FA0* pObject);   // 0x0000000140855A40
void sub_000000014098C520(sub_000000014098C520Strc* p);   // 0x000000014098C520

struct RefCount_14085EBF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Owner_14085EBF0
{
    char unk0x00[0xA8];
    RefCount_14085EBF0* pRep;              // 0xA8
    sub_000000014098C520Strc* pShared;     // 0xB0
    char unk0xB8[0x10];
    char aObjectC8[0xB0];                  // 0xC8
    char aObject178[0xB0];                 // 0x178
    char aObject228[0xB0];                 // 0x228
    char aObject2D8[0xB0];                 // 0x2D8
};

// Tears down the four members, releases the shared buffer, then drops the shared reference.
// 0x000000014085EBF0
void sub_000000014085EBF0(Owner_14085EBF0* pThis)
{
    sub_0000000140855A40((Object_00000001409A2FA0*)pThis->aObject2D8);
    sub_0000000140855A40((Object_00000001409A2FA0*)pThis->aObject228);
    sub_0000000140855A40((Object_00000001409A2FA0*)pThis->aObject178);
    sub_0000000140855A40((Object_00000001409A2FA0*)pThis->aObjectC8);
    if (pThis->pShared)
        sub_000000014098C520(pThis->pShared);
    RefCount_14085EBF0* pRep = pThis->pRep;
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
