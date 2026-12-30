#include <intrin.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The shared text of a name: count, length, capacity, then the characters.
struct StringRep_14050C8D0
{
    volatile long nRefs;                    // 0x00
    char pad04[4];
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aText[1];                          // 0x18
};
struct Name_1408E0E50
{
    StringRep_14050C8D0* pRep;

    Name_1408E0E50(const Name_1408E0E50& t) : pRep(t.pRep) { _InterlockedIncrement(&pRep->nRefs); }
    ~Name_1408E0E50()
    {
        if (_InterlockedDecrement(&pRep->nRefs) <= 0)
            sub_0000000140B3AC60()->Free(pRep);
    }
};

// The value of an attribute, up to four numbers.
union Value_1408E0E50
{
    int value;
    unsigned char aBytes[16];
};

// An attribute that waits for the effect to exist.
#pragma pack(push, 4)
struct Entry_1408E0E50
{
    Name_1408E0E50 tName;                    // 0x00
    int nKind;                              // 0x08
    Value_1408E0E50 tData;                   // 0x0C

    Entry_1408E0E50(const Name_1408E0E50& t, int n, const Value_1408E0E50& tValue) : tName(t), nKind(n), tData(tValue) {}
};
#pragma pack(pop)
struct Array_1408E1210;
struct Entry_1408E1210;
Entry_1408E1210* sub_00000001408E1210(Array_1408E1210* pArray, Entry_1408E1210* pEntry);   // 0x00000001408E1210

// The running effect (PopcornFX).
struct Effect_1408E0E50
{
    char pad00[0x38];
    unsigned int nState;                    // 0x38: the top bit is set once it is closed

    bool IsClosed() const { return (nState >> 31) != 0; }
};
int* sub_0000000140E81590(Effect_1408E0E50* pEffect, int* pId, const char* szName);   // 0x0000000140E81590
// Sets the value of an attribute by its number. LTCG dropped the last argument; the Debug build's typed wrappers
// (0x142FDCE30 for a float) all pass 0 for it.
bool sub_0000000140E81680(Effect_1408E0E50* pEffect, int nId, int nType, const void* pValue, bool bLast);   // 0x0000000140E81680
struct Settings_1408E0E50
{
    char pad00[0x10];
    Effect_1408E0E50* pEffect;               // 0x10
    bool bOpen;                             // 0x18
    bool bFixed;                            // 0x19
    char pad1A[0x30 - 0x1A];
    char aWaiting[0x18];                    // 0x30

    bool IsOpen() const
    {
        if (pEffect)
            return !pEffect->IsClosed();
        return bOpen;
    }
};

// Sets the attribute of the running effect, if there is one.
inline bool SetNow_1408E0E50(const Settings_1408E0E50* pSettings, const Name_1408E0E50& tName, int value)
{
    if (pSettings->IsOpen() && pSettings->pEffect)
    {
        Effect_1408E0E50* pEffect = pSettings->pEffect;
        int nId;
        return sub_0000000140E81680(pEffect, *sub_0000000140E81590(pEffect, &nId, tName.pRep->aText), 0x19, &value, false);
    }
    return false;
}

// Sets the named number of the effect, or keeps it for later when there is none yet. True when it was set.
// 0x00000001408E0E50
bool sub_00000001408E0E50(Settings_1408E0E50* pThis, const Name_1408E0E50& tName, int value)
{
    if (SetNow_1408E0E50(pThis, tName, value))
        return true;
    if (!pThis->bFixed)
    {
        Value_1408E0E50 tValue;
        tValue.value = value;
        Entry_1408E0E50 tEntry(tName, 6, tValue);
        sub_00000001408E1210(reinterpret_cast<Array_1408E1210*>(pThis->aWaiting), reinterpret_cast<Entry_1408E1210*>(&tEntry));
    }
    return false;
}
