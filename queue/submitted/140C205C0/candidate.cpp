#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct String_1404D4C60
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x3D];                       // 0x18

    String_1404D4C60(String_1404D4C60&& other);   // 0x00000001404D4C60
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 60-character local buffer.
struct LongString_140C205C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the local buffer
    char aBuffer[0x40];                     // 0x18

    void ConstructFrom(LongString_140C205C0& tOther)
    {
        ::new (this) String_1404D4C60(reinterpret_cast<String_1404D4C60&&>(tOther));
    }
    void Assign(LongString_140C205C0& tOther)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(tOther));
    }
};

struct OptionalString_140C205C0
{
    LongString_140C205C0 tValue;            // 0x00
    bool bHasValue;                         // 0x58

    void Reset()
    {
        if (bHasValue && tValue.nCapacity >= 0)
        {
            void* pMemory = tValue.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        bHasValue = false;
    }
};

// Swaps two optional strings.
// 0x0000000140C205C0
void sub_0000000140C205C0(OptionalString_140C205C0* pLeft, OptionalString_140C205C0* pRight)
{
    if (pLeft->bHasValue && pRight->bHasValue)
    {
        LongString_140C205C0 tTemp;
        tTemp.ConstructFrom(pLeft->tValue);
        pLeft->tValue.Assign(pRight->tValue);
        pRight->tValue.Assign(tTemp);
        if ((tTemp.nCapacity & 0x8000000000000000ull) == 0)
        {
            void* pMemory = tTemp.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    else if (pLeft->bHasValue)
    {
        pRight->tValue.ConstructFrom(pLeft->tValue);
        pRight->bHasValue = true;
        pLeft->Reset();
    }
    else if (pRight->bHasValue)
    {
        pLeft->tValue.ConstructFrom(pRight->tValue);
        pLeft->bHasValue = true;
        pRight->Reset();
    }
}
