extern "C" long _InterlockedDecrement(long volatile* pnValue);
#pragma intrinsic(_InterlockedDecrement)

// Shared-pointer control block: uses at +8, weak refs at +0xC.
struct RefCount_14085F620
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    unsigned long nUses;               // 0x08
    unsigned long nWeaks;               // 0x0C
};

struct Object_14085F620
{
    char unk0x000[0x28];
    char tMember;                       // 0x28
    char unk0x029[0xF0 - 0x29];
    void* pF0;                          // 0xF0
    char unk0x0F8[0x8];
    RefCount_14085F620* pRep;           // 0x100
};

void sub_000000014098C480(void* pObject);   // 0x000000014098C480
void sub_0000000140855A40(void* pMember);   // 0x0000000140855A40

// 0x000000014085F620
void sub_000000014085F620(Object_14085F620* pObject)
{
    RefCount_14085F620* pRep = pObject->pRep;
    if (pRep)
    {
        if (_InterlockedDecrement(reinterpret_cast<volatile long*>(&pRep->nUses)) == 0)
        {
            pRep->Destroy();
            if (_InterlockedDecrement(reinterpret_cast<volatile long*>(&pRep->nWeaks)) == 0)
                pRep->DeleteThis();
        }
    }
    if (pObject->pF0)
        sub_000000014098C480(pObject->pF0);
    sub_0000000140855A40(&pObject->tMember);
}
