// Assigns a text view to an optional string (0x31-character buffer of its own): builds a string from the view, wraps
// it in an engaged temporary, swaps that with this one and destroys the temporaries.
#include <new>
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14005CEA0;
void sub_000000014005CEA0(String_14005CEA0* pString, unsigned long long nRequired);   // 0x000000014005CEA0

struct View_140B8AD10
{
    const char* pText;                          // 0x00
    unsigned long long nLength;                 // 0x08
};

struct String_1407496C0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x32];                         // 0x18

    String_1407496C0(String_1407496C0&& other);   // 0x00000001407496C0

    String_1407496C0(const View_140B8AD10& tView)
    {
        const char* pText = tView.pText;
        unsigned long long nLength = tView.nLength;
        nSize = 0;
        pData = aBuffer;
        *(unsigned long long*)((char*)this + 0x10) = 0x8000000000000031ULL;
        aBuffer[0] = 0;
        sub_000000014005CEA0((String_14005CEA0*)this, nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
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

    Optional_140749500(String_1407496C0&& tFrom)
    {
        bSet = true;
        new (&tValue) String_1407496C0(static_cast<String_1407496C0&&>(tFrom));
    }
    ~Optional_140749500()
    {
        if (bSet)
            tValue.~String_1407496C0();
        bSet = false;
    }
};

void sub_00000001407495A0(Optional_140749500* pLeft, Optional_140749500* pRight);   // 0x00000001407495A0

// 0x0000000140B8AD10
Optional_140749500* sub_0000000140B8AD10(Optional_140749500* pThis, const View_140B8AD10* pView)
{
    String_1407496C0 tString(*pView);
    Optional_140749500 tTemp(static_cast<String_1407496C0&&>(tString));
    sub_00000001407495A0(&tTemp, pThis);
    return pThis;
}
