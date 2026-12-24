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
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct String_140488540
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x3D];                       // 0x18

    String_140488540(String_140488540&& other);   // 0x0000000140488540
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 60-character local buffer.
struct LongString_140BA58F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the local buffer
    char aBuffer[0x40];                     // 0x18

    void ConstructFrom(LongString_140BA58F0& tOther)
    {
        ::new (this) String_140488540(reinterpret_cast<String_140488540&&>(tOther));
    }
    void Assign(LongString_140BA58F0& tOther)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(reinterpret_cast<String_14007A040&>(tOther));
    }
};

struct OptionalString_140BA58F0
{
    LongString_140BA58F0 tValue;            // 0x00
    bool bHasValue;                         // 0x58

    void Reset()
    {
        if (bHasValue && tValue.nCapacity >= 0)
        {
            void* pMemory = tValue.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        bHasValue = false;
    }
};

// Swaps two optional strings.
// 0x0000000140BA58F0
void sub_0000000140BA58F0(OptionalString_140BA58F0* pLeft, OptionalString_140BA58F0* pRight)
{
    if (pLeft->bHasValue && pRight->bHasValue)
    {
        LongString_140BA58F0 tTemp;
        tTemp.ConstructFrom(pLeft->tValue);
        pLeft->tValue.Assign(pRight->tValue);
        pRight->tValue.Assign(tTemp);
        if ((tTemp.nCapacity & 0x8000000000000000ull) == 0)
        {
            void* pMemory = tTemp.pData;
            sub_0000000140B3AC60()->Free(pMemory);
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
