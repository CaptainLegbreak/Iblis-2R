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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* szText);
    __forceinline ~String_1400357E0();
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

__forceinline String_1400357E0::String_1400357E0(const char* szText)
{
    sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0);
}

__forceinline String_1400357E0::~String_1400357E0()
{
    if (!(nCapacity & 0x8000000000000000ull))
    {
        sub_0000000140B3AC60()->Free(pData);
    }
}

extern "C" int isalpha(int nChar);   // 0x00000001414F2210

struct NameChecker_1402DC520
{
    virtual void Slot0();
    virtual bool Check(const String_1400357E0* pName);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
extern Tagged14005F1C0 g_0000000141E9E550;   // 0x0000000141E9E550

extern "C" __declspec(thread) int _Init_thread_epoch;
// non-original: the guard of a function-local static, spelled out as the compiler writes it (as in 0x0000000140151210).
namespace crt
{
void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_0000000141524F40();   // 0x0000000141524F40
void sub_00000001402DABE0();   // 0x00000001402DABE0
extern int g_0000000141E9E4C4;   // 0x0000000141E9E4C4

inline NameChecker_1402DC520* GetNameChecker()
{
    if (g_0000000141E9E4C4 > _Init_thread_epoch)
    {
        crt::_Init_thread_header(&g_0000000141E9E4C4);
        if (g_0000000141E9E4C4 == -1)
        {
            sub_00000001402DABE0();
            atexit(sub_0000000141524F40);
            crt::_Init_thread_footer(&g_0000000141E9E4C4);
        }
    }
    if (g_0000000141E9E550.nValue & 1)
        return reinterpret_cast<NameChecker_1402DC520*>(g_0000000141E9E550.nValue & ~1ull);
    return reinterpret_cast<NameChecker_1402DC520*>(&g_0000000141E9E550);
}

// 0x00000001402DC520
bool sub_00000001402DC520(const String_1400357E0* pName, bool bStrict)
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

    String_1400357E0 tName(pName->pData);
    return GetNameChecker()->Check(&tName);
}
