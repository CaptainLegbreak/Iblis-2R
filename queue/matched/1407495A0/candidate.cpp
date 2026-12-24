// Swaps two optional strings (a string with a 0x31-character buffer of its own, plus an engaged flag): swaps the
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The move assignment shared (folded) with the 16-character-buffer string: it only touches the pointer, size and
// capacity words and the first buffer bytes, which both layouts place alike.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct String_1407496C0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x32];                         // 0x18

    String_1407496C0(String_1407496C0&& other);   // 0x00000001407496C0

    void Assign(String_1407496C0& other)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(*reinterpret_cast<String_14007A040*>(&other));
    }
    ~String_1407496C0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Optional_140749500
{
    union
    {
        String_1407496C0 tValue;                // 0x00
    };
    bool bSet;                                  // 0x50

    void Reset()
    {
        if (bSet)
            tValue.~String_1407496C0();
        bSet = false;
    }
};

// 0x00000001407495A0
void sub_00000001407495A0(Optional_140749500* pLeft, Optional_140749500* pRight)
{
    if (pLeft->bSet && pRight->bSet)
    {
        String_1407496C0 tTemp(static_cast<String_1407496C0&&>(pLeft->tValue));
        pLeft->tValue.Assign(pRight->tValue);
        pRight->tValue.Assign(tTemp);
    }
    else if (pLeft->bSet)
    {
        new (&pRight->tValue) String_1407496C0(static_cast<String_1407496C0&&>(pLeft->tValue));
        pRight->bSet = true;
        pLeft->Reset();
    }
    else if (pRight->bSet)
    {
        new (&pLeft->tValue) String_1407496C0(static_cast<String_1407496C0&&>(pRight->tValue));
        pLeft->bSet = true;
        pRight->Reset();
    }
}
