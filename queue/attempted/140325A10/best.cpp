#include <cstring>

// Checks a name: in the strict form 2 to 15 characters, letters plus at most one '-' or '_', starting and ending
// with a letter; otherwise through the shared name checker built on first use.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* szText);
    __forceinline ~String_140035890();
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

__forceinline String_140035890::String_140035890(const char* szText)
{
    sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
}

__forceinline String_140035890::~String_140035890()
{
    if (!(nCapacity & 0x8000000000000000ull))
    {
        sub_0000000140BB4BD0()->Free(pData);
    }
}

extern "C" int isalpha(int nChar);   // 0x0000000141580930

struct NameChecker_140325A10
{
    virtual void Slot0();
    virtual bool Check(const String_140035890* pName);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
extern Tagged14005F1C0 g_0000000141F8D960;   // 0x0000000141F8D960

extern "C" __declspec(thread) int _Init_thread_epoch;
// non-original: the guard of a function-local static, spelled out as the compiler writes it (as in 0x0000000140185AE0).
namespace crt
{
void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B36C0();   // 0x00000001415B36C0
void sub_00000001403240D0();   // 0x00000001403240D0
extern int g_0000000141F8D8D4;   // 0x0000000141F8D8D4

inline NameChecker_140325A10* GetNameChecker()
{
    if (g_0000000141F8D8D4 > _Init_thread_epoch)
    {
        crt::_Init_thread_header(&g_0000000141F8D8D4);
        if (g_0000000141F8D8D4 == -1)
        {
            sub_00000001403240D0();
            atexit(sub_00000001415B36C0);
            crt::_Init_thread_footer(&g_0000000141F8D8D4);
        }
    }
    if (g_0000000141F8D960.nValue & 1)
        return reinterpret_cast<NameChecker_140325A10*>(g_0000000141F8D960.nValue & ~1ull);
    return reinterpret_cast<NameChecker_140325A10*>(&g_0000000141F8D960);
}

// 0x0000000140325A10
bool sub_0000000140325A10(const String_140035890* pName, bool bStrict)
{
    if (bStrict)
    {
        long long nLetters = 0;
        for (const char* p = pName->pData; p != pName->pData + pName->nSize; ++p)
        {
            if (isalpha((unsigned char)*p))
                ++nLetters;
        }

        long long nSeparators = 0;
        for (const char* p = pName->pData; p != pName->pData + pName->nSize; ++p)
        {
            if (*p == '-' || *p == '_')
                ++nSeparators;
        }

        return pName->nSize - 2 <= 13 && nSeparators <= 1 && nLetters + nSeparators == (long long)pName->nSize &&
               isalpha((unsigned char)pName->pData[0]) && isalpha((unsigned char)pName->pData[pName->nSize - 1]);
    }

    String_140035890 tName(pName->pData);
    return GetNameChecker()->Check(&tName);
}
