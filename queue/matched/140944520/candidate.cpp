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

struct StringArray_14005CB50
{
    String_000000014005D040* pData;             // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Grow(unsigned long long nMinimum);
    __forceinline void PushBack(String_000000014005D040&& tValue);
};

struct Array_14005CE30;
void sub_000000014005CCD0(Array_14005CE30* pArray, unsigned long long nMinimum);   // 0x000000014005CCD0

void StringArray_14005CB50::PushBack(String_000000014005D040&& tValue)
{
    long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        sub_000000014005CCD0(reinterpret_cast<Array_14005CE30*>(this), nCapacity + 1);
    String_000000014005D040* pEnd = pData + nCount;
    String_000000014005D040* pSource = (unsigned long long)nIndex < nCount ? pData + nIndex : &tValue;
    pEnd->String_000000014005D040::String_000000014005D040(static_cast<String_000000014005D040&&>(*pSource));
    ++nCount;
}

void sub_0000000140B4C850(char* szOut, int nSize, const void* pPath);   // 0x0000000140B4C850

struct Context_140944520
{
    char unk0x00[0x58];
    StringArray_14005CB50 tPaths;               // 0x58
};
struct Visitor_140944520
{
    void* pVtbl;                                // 0x00
    Context_140944520* pContext;                // 0x08
};
struct Entry_140944520
{
    const char* szPath;                         // 0x00
};

// Adds the entry's path, normalised by 0x140B4C850, to the context's list of paths.
// 0x0000000140944520
void sub_0000000140944520(Visitor_140944520* pThis, const Entry_140944520* pEntry)
{
    char szPath[0x30C];
    sub_0000000140B4C850(szPath, sizeof(szPath), pEntry->szPath);
    StringArray_14005CB50* pPaths = &pThis->pContext->tPaths;
    pPaths->PushBack(String_000000014005D040(szPath));
}
