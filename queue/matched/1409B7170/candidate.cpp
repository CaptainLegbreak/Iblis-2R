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

struct Array_14005CE20;
void sub_000000014005CCC0(Array_14005CE20* pArray, unsigned long long nMinimum);   // 0x000000014005CCC0

void StringArray_14005CB40::PushBack(String_000000014005D060&& tValue)
{
    long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        sub_000000014005CCC0(reinterpret_cast<Array_14005CE20*>(this), nCapacity + 1);
    String_000000014005D060* pEnd = pData + nCount;
    String_000000014005D060* pSource = (unsigned long long)nIndex < nCount ? pData + nIndex : &tValue;
    pEnd->String_000000014005D060::String_000000014005D060(static_cast<String_000000014005D060&&>(*pSource));
    ++nCount;
}

void sub_0000000140BC6CC0(char* szOut, int nSize, const void* pPath);   // 0x0000000140BC6CC0

struct Context_1409B7170
{
    char unk0x00[0x58];
    StringArray_14005CB40 tPaths;               // 0x58
};
struct Visitor_1409B7170
{
    void* pVtbl;                                // 0x00
    Context_1409B7170* pContext;                // 0x08
};
struct Entry_1409B7170
{
    const char* szPath;                         // 0x00
};

// Adds the entry's path, normalised by 0x140BC6CC0, to the context's list of paths.
// 0x00000001409B7170
void sub_00000001409B7170(Visitor_1409B7170* pThis, const Entry_1409B7170* pEntry)
{
    char szPath[0x30C];
    sub_0000000140BC6CC0(szPath, sizeof(szPath), pEntry->szPath);
    StringArray_14005CB40* pPaths = &pThis->pContext->tPaths;
    pPaths->PushBack(String_000000014005D060(szPath));
}
