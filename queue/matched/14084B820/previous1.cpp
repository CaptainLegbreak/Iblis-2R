#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // 0x000000014005D060
    String_000000014005D060(String_000000014005D060&& other);
    String_000000014005D060(const char* pText)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, *pText ? strlen(pText) : 0);
    }
    ~String_000000014005D060()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct StringArray_14005CB40
{
    String_000000014005D060* pData;             // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Grow(unsigned long long nMinimum);
    __forceinline void PushBack(String_000000014005D060&& tValue);
};

void sub_000000014005CCC0(StringArray_14005CB40* pArray, unsigned long long nMinimum);   // 0x000000014005CCC0

void StringArray_14005CB40::PushBack(String_000000014005D060&& tValue)
{
    long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        sub_000000014005CCC0(this, nCapacity + 1);
    String_000000014005D060* pEnd = pData + nCount;
    String_000000014005D060* pSource = (unsigned long long)nIndex < nCount ? pData + nIndex : &tValue;
    pEnd->String_000000014005D060::String_000000014005D060(static_cast<String_000000014005D060&&>(*pSource));
    ++nCount;
}

struct Slot_14084B820
{
    StringArray_14005CB40 tNames;               // 0x00
    char pad0x18[0x28];
};
extern Slot_14084B820 g_0000000141E4B2D0[];   // 0x0000000141E4B2D0

// Adds a name to the list of the given slot.
// 0x000000014084B820
void sub_000000014084B820(void* pUnused, int nSlot, const char* pName)
{
    StringArray_14005CB40* pNames = &g_0000000141E4B2D0[nSlot].tNames;
    pNames->PushBack(String_000000014005D060(pName));
}
