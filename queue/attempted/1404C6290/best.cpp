struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;

// A string: inline buffer, the top bit of its capacity says the storage is not owned.
struct String_1404C6290
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_1404C6290() : pData(aBuffer), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_1404C6290()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Manager;
struct Owner;
bool sub_0000000140C09180(Manager* pManager, Owner* pKey, String_140035890* pValue);   // 0x0000000140C09180

// What the global callback holds (inline, or on the heap with bit 0 of the first word set).
struct Target_1404C6290
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(bool* pFound);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern Tagged14005F1C0 g_00000001419F2558;   // 0x00000001419F2558

static __forceinline Target_1404C6290* Target_1404C6290_Get()
{
    return g_00000001419F2558.bHeap
        ? reinterpret_cast<Target_1404C6290*>(g_00000001419F2558.nValue & ~1ull)
        : reinterpret_cast<Target_1404C6290*>(&g_00000001419F2558);
}

static __forceinline void Target_1404C6290_Call(bool bFound)
{
    Target_1404C6290_Get()->Invoke(&bFound);
}

extern bool g_0000000141D705D5;   // 0x0000000141D705D5
extern bool g_0000000141D705D7;   // 0x0000000141D705D7
extern bool g_0000000141D70683;   // 0x0000000141D70683

struct Account_1404C6290
{
    char _unk0x00[0x30];
    char tInfo[8];                          // 0x30
};

void sub_00000001404C63D0(void* pUnused, void* pInfo);   // 0x00000001404C63D0
void sub_00000001404C6580();   // 0x00000001404C6580

// Looks the account's owner up, records whether it was found, hands that to the pending callback (then drops the
// callback) and marks the check done.
// 0x00000001404C6290
void sub_00000001404C6290(Account_1404C6290* pAccount)
{
    String_1404C6290 sValue;
    Manager* pManager = (Manager*)sub_0000000140C062C0();
    bool bFound = sub_0000000140C09180(pManager, (Owner*)pAccount, (String_140035890*)&sValue);
    if (bFound && pAccount)
    {
        sub_00000001404C63D0(nullptr, pAccount->tInfo);
        sub_00000001404C6580();
    }
    g_0000000141D705D5 = bFound;
    g_0000000141D70683 = false;
    if (Target_1404C6290_Get())
        Target_1404C6290_Call(bFound);
    Target_1404C6290* pTarget = Target_1404C6290_Get();
    if (pTarget)
    {
        pTarget->Destroy(0);
        sub_000000014005F1C0(&g_00000001419F2558);
    }
    g_0000000141D705D7 = true;
}
