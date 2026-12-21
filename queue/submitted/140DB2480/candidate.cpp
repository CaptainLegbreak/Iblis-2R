struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

// A child that takes the same flag (only slot 14 is used here).
struct IFlagChild_140DB2480
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual int SetFlag(bool bOn);
};

struct System_140DB2480
{
    char pad0000[0x9D20];
    CRITICAL_SECTION* pLock;                // 0x9D20
};

struct Owner_140DB2480
{
    char pad000[0x10];
    System_140DB2480* pSystem;              // 0x010
    char pad018[0x34];
    unsigned int nFlags;                    // 0x04C
    char pad050[0x70];
    int nChildren;                          // 0x0C0
    char pad0C4[4];
    IFlagChild_140DB2480* aChildren[1];     // 0x0C8
};

// Sets or clears flag 0x20 and, unless flag 0x4000 is set, passes it on to every child under the system lock;
// returns the last child's result (0 when none ran).
// 0x0000000140DB2480
int sub_0000000140DB2480(Owner_140DB2480* pThis, bool bOn)
{
    CRITICAL_SECTION* pLock = pThis->pSystem->pLock;
    pThis->nFlags = bOn ? (pThis->nFlags | 0x20) : (pThis->nFlags & ~0x20u);
    int nResult = 0;
    if (!(pThis->nFlags & 0x4000))
    {
        if (pLock)
            EnterCriticalSection(pLock);
        for (int i = 0; i < pThis->nChildren; i++)
            nResult = pThis->aChildren[i]->SetFlag(bOn);
        if (pLock)
            LeaveCriticalSection(pLock);
    }
    return nResult;
}
