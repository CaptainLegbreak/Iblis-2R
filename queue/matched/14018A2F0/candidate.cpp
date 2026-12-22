extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs this unit declares it on its own view of the same types
const char* sub_00000001400A0720(int);   // 0x00000001400A0720

inline unsigned long long Length_14018A2F0(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

// A string with a 16-byte inline buffer; a negative capacity marks storage it does not own.
struct String_14018A2F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    explicit String_14018A2F0(const char* psz)
    {
        sub_000000014005CDA0(this, psz, Length_14018A2F0(psz));
    }
    ~String_14018A2F0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Key_14018A2F0
{
    int nId;                                // 0x00
    bool bFlag;                             // 0x04
};

struct Slot_14018A2F0
{
    char aData[0x28];
};

struct Panel_14018A2F0
{
    char pad000[0x168];
    int aIds[16];                           // 0x168
    char pad1A8[0x1B0 - 0x1A8];
    Slot_14018A2F0 aSlots[16];              // 0x1B0
};

void sub_000000014018A3E0(Panel_14018A2F0* pThis, String_14018A2F0* pName, Slot_14018A2F0* pSlot, Key_14018A2F0* pKey);   // 0x000000014018A3E0

// Fills the slot of the panel that holds this id with the id's name; nothing when the id is not on the panel.
// 0x000000014018A2F0
void sub_000000014018A2F0(Panel_14018A2F0* pThis, int nId)
{
    int nIndex = 0;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    long long i = 0;
    for (const int* pId = pThis->aIds; i < 16; ++nIndex, ++i, ++pId)
    {
        if (*pId == nId)
        {
            Key_14018A2F0 tKey;
            tKey.bFlag = true;
            tKey.nId = nId;
            String_14018A2F0 tName(sub_00000001400A0720(nId));
            sub_000000014018A3E0(pThis, &tName, &pThis->aSlots[nIndex], &tKey);
            return;
        }
    }
}
