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

struct String_14009FF10;
void sub_000000014005CEA0(String_14009FF10* pString, unsigned long long nRequired);   // 0x000000014005CEA0
String_14009FF10* sub_000000014009FF10(String_14009FF10* pThis, unsigned long long nPos, unsigned long long nCount, const char* pSrc, unsigned long long nSrc);   // 0x000000014009FF10

struct View_140AA86E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

inline int Compare_140AA86E0(const View_140AA86E0& a, const View_140AA86E0& b)
{
    unsigned long long n = b.nSize < a.nSize ? b.nSize : a.nSize;
    if (n)
    {
        int r = memcmp(a.pData, b.pData, n);
        if (r)
            return r;
    }
    return (int)(a.nSize - b.nSize);
}

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140AA86E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x9B];                     // 0x18

    String_140AA86E0(const char* pText, unsigned long long nLength)
    {
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000009AULL;
        sub_000000014005CEA0((String_14009FF10*)this, nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    ~String_140AA86E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Target_140AA86E0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual int Open(const View_140AA86E0* pPath);   // +0x28
};

struct Alias_140AA86E0
{
    char pad00[0x88];
    Target_140AA86E0* pTarget;              // 0x88
    struct { const char* pData; volatile unsigned long long nSize; } tPrefix;   // 0x90
    char padA0[0x18];
    View_140AA86E0 tReplacement;            // 0xB8

    int sub_0000000140AA86E0(const View_140AA86E0* pPath);
};

// Opens the path through the target when it starts with this alias's prefix, the prefix swapped for the replacement.
// 0x0000000140AA86E0
int Alias_140AA86E0::sub_0000000140AA86E0(const View_140AA86E0* pPath)
{
    String_140AA86E0 tPath(pPath->pData, pPath->nSize);
    int nResult = 0;
    View_140AA86E0 tHead;
    tHead.pData = tPath.pData;
    tHead.nSize = tPrefix.nSize < tPath.nSize ? tPrefix.nSize : tPath.nSize;
    View_140AA86E0 tPre; tPre.pData = tPrefix.pData; tPre.nSize = tPrefix.nSize;
    if (Compare_140AA86E0(tHead, tPre) == 0)
    {
        sub_000000014009FF10((String_14009FF10*)&tPath, 0, tPrefix.nSize, tReplacement.pData, tReplacement.nSize);
        View_140AA86E0 tView;
        tView.pData = tPath.pData;
        tView.nSize = tPath.nSize;
        nResult = pTarget->Open(&tView);
    }
    return nResult;
}
