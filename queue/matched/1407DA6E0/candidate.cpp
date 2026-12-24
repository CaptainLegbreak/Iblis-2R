#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // 0x000000014005D040
    String_000000014005D040(String_000000014005D040&& other);
    String_000000014005D040(const char* pText)
    {
        sub_000000014005CDB0((String_1400357E0*)this, pText, *pText ? strlen(pText) : 0);
    }
    ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Array_14005CE30
{
    String_000000014005D040* pData;             // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Grow(unsigned long long nMinimum);
    __forceinline void PushBack(String_000000014005D040&& tValue);
};

void sub_000000014005CCD0(Array_14005CE30* pArray, unsigned long long nRequired);   // 0x000000014005CCD0

void Array_14005CE30::PushBack(String_000000014005D040&& tValue)
{
    long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        sub_000000014005CCD0(this, nCapacity + 1);
    String_000000014005D040* pEnd = pData + nCount;
    String_000000014005D040* pSource = (unsigned long long)nIndex < nCount ? pData + nIndex : &tValue;
    pEnd->String_000000014005D040::String_000000014005D040(static_cast<String_000000014005D040&&>(*pSource));
    ++nCount;
}

struct Slot_1407DA6E0
{
    Array_14005CE30 tNames;               // 0x00
    char pad0x18[0x28];
};
extern Slot_1407DA6E0 g_0000000141D5C020[];   // 0x0000000141D5C020

// Adds a name to the list of the given slot.
// 0x00000001407DA6E0
void sub_00000001407DA6E0(void* pUnused, int nSlot, const char* pName)
{
    Array_14005CE30* pNames = &g_0000000141D5C020[nSlot].tNames;
    pNames->PushBack(String_000000014005D040(pName));
}
