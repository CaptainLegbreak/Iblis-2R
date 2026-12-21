// Swaps two optional strings (a string with a 0x10-character buffer of its own, plus an engaged flag): swaps the
// strings through a temporary when both are engaged, otherwise moves the engaged one across and resets it.
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The move assignment shared (folded) with the 16-character-buffer string: it only touches the pointer, size and
// capacity words and the first buffer bytes, which both layouts place alike.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct String_1408E7980
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x11];                         // 0x18

    String_1408E7980(String_1408E7980&& other);   // 0x00000001408E7980

    void Assign(String_1408E7980& other)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(*reinterpret_cast<String_140088E90*>(&other));
    }
    ~String_1408E7980()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Optional_140C51DD0
{
    union
    {
        String_1408E7980 tValue;                // 0x00
    };
    bool bSet;                                  // 0x30

    void Reset()
    {
        if (bSet)
            tValue.~String_1408E7980();
        bSet = false;
    }
};

// 0x0000000140C51DD0
void sub_0000000140C51DD0(Optional_140C51DD0* pLeft, Optional_140C51DD0* pRight)
{
    if (pLeft->bSet && pRight->bSet)
    {
        String_1408E7980 tTemp(static_cast<String_1408E7980&&>(pLeft->tValue));
        pLeft->tValue.Assign(pRight->tValue);
        pRight->tValue.Assign(tTemp);
    }
    else if (pLeft->bSet)
    {
        new (&pRight->tValue) String_1408E7980(static_cast<String_1408E7980&&>(pLeft->tValue));
        pRight->bSet = true;
        pLeft->Reset();
    }
    else if (pRight->bSet)
    {
        new (&pLeft->tValue) String_1408E7980(static_cast<String_1408E7980&&>(pRight->tValue));
        pLeft->bSet = true;
        pRight->Reset();
    }
}
