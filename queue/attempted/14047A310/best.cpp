struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;

// A string: inline buffer, the top bit of its capacity says the storage is not owned.
struct String_14047A310
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_14047A310() : pData(aBuffer), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_14047A310()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Manager;
struct Owner;
bool sub_0000000140B8E4B0(Manager* pManager, Owner* pKey, String_1400357E0* pValue);   // 0x0000000140B8E4B0

// What the global callback holds (inline, or on the heap with bit 0 of the first word set).
struct Target_14047A310
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(bool* pFound);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
extern Tagged14005F1C0 g_00000001419034E8;   // 0x00000001419034E8

static __forceinline Target_14047A310* Target_14047A310_Get()
{
    return g_00000001419034E8.bHeap
        ? reinterpret_cast<Target_14047A310*>(g_00000001419034E8.nValue & ~1ull)
        : reinterpret_cast<Target_14047A310*>(&g_00000001419034E8);
}

static __forceinline void Target_14047A310_Call(bool bFound)
{
    Target_14047A310_Get()->Invoke(&bFound);
}

extern bool g_0000000141C813C9;   // 0x0000000141C813C9
extern bool g_0000000141C813CB;   // 0x0000000141C813CB
extern bool g_0000000141C79063;   // 0x0000000141C79063

struct Account_14047A310
{
    char _unk0x00[0x30];
    char tInfo[8];                          // 0x30
};

void sub_000000014047A450(void* pUnused, void* pInfo);   // 0x000000014047A450
void sub_000000014047A600();   // 0x000000014047A600

// Looks the account's owner up, records whether it was found, hands that to the pending callback (then drops the
// callback) and marks the check done.
// 0x000000014047A310
void sub_000000014047A310(Account_14047A310* pAccount)
{
    String_14047A310 sValue;
    Manager* pManager = (Manager*)sub_0000000140B8B7B0();
    bool bFound = sub_0000000140B8E4B0(pManager, (Owner*)pAccount, (String_1400357E0*)&sValue);
    if (bFound && pAccount)
    {
        sub_000000014047A450(nullptr, pAccount->tInfo);
        sub_000000014047A600();
    }
    g_0000000141C813C9 = bFound;
    g_0000000141C79063 = false;
    if (Target_14047A310_Get())
        Target_14047A310_Call(bFound);
    Target_14047A310* pTarget = Target_14047A310_Get();
    if (pTarget)
    {
        pTarget->Destroy(0);
        sub_000000014005EF70(&g_00000001419034E8);
    }
    g_0000000141C813CB = true;
}
