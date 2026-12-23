// iblis: std:c++17
// Gives an optional 64-byte-buffer string a new value from a text view: builds the string, wraps it in an engaged
// optional, and swaps that with this one.
#include <new>
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

struct TextView_140C0FE30
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct Inner_14051EDB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInBuffer : 1;       //      set: the text is in aBuffer
    char aBuffer[64];                       // 0x18

    __forceinline Inner_14051EDB0(const char* pText, unsigned long long nLength)
    {
        nSize = 0;
        pData = aBuffer;
        *(unsigned long long*)(&nSize + 1) = 0x800000000000003F;
        aBuffer[0] = 0;
        sub_000000014005CEC0((String_14005CEC0*)this, nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    __forceinline Inner_14051EDB0& operator=(Inner_14051EDB0&& tOther)
    {
        ((String_140088E90*)this)->MoveFrom((String_140088E90&)tOther);
        return *this;
    }
    __forceinline ~Inner_14051EDB0()
    {
        if (!bInBuffer)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
__forceinline void Swap_140C0FE30(Inner_14051EDB0& tA, Inner_14051EDB0& tB)
{
    Inner_14051EDB0 tCopy(static_cast<Inner_14051EDB0&&>(tA));
    tA = static_cast<Inner_14051EDB0&&>(tB);
    tB = static_cast<Inner_14051EDB0&&>(tCopy);
}

struct Optional_140C0FE30
{
    union
    {
        Inner_14051EDB0 tValue;             // 0x00
    };
    bool bSet;                              // 0x58

    __forceinline Optional_140C0FE30(Inner_14051EDB0&& tFrom) : bSet(true) { new (&tValue) Inner_14051EDB0(static_cast<Inner_14051EDB0&&>(tFrom)); }
    __forceinline ~Optional_140C0FE30() { Reset(); }
    __forceinline void Reset()
    {
        if (bSet)
            tValue.~Inner_14051EDB0();
        bSet = false;
    }
    __forceinline void Take(Inner_14051EDB0& tFrom)
    {
        new (&tValue) Inner_14051EDB0(static_cast<Inner_14051EDB0&&>(tFrom));
        bSet = true;
    }
    __forceinline void Swap(Optional_140C0FE30& tOther)
    {
        if (bSet && tOther.bSet)
            Swap_140C0FE30(tValue, tOther.tValue);
        else if (bSet)
            tOther.Take(tValue);
        else if (tOther.bSet)
        {
            Take(tOther.tValue);
            tOther.Reset();
        }
    }
    Optional_140C0FE30& sub_0000000140C0FE30(const TextView_140C0FE30& tText);
};

// 0x0000000140C0FE30
Optional_140C0FE30& Optional_140C0FE30::sub_0000000140C0FE30(const TextView_140C0FE30& tText)
{
    Inner_14051EDB0 tString(tText.pData, tText.nSize);
    Optional_140C0FE30 tNew(static_cast<Inner_14051EDB0&&>(tString));
    tNew.Swap(*this);
    return *this;
}
