// Formats a message into a stack buffer and, when it is not empty, returns it as a new shared string object.
#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)
typedef char* sub_00000001407E4DB0_Args;
extern "C" void __cdecl __va_start(sub_00000001407E4DB0_Args* pArgs, ...);

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern void* g_0000000141E2A1F0; // 0x0000000141E2A1F0

void* sub_000000014005F3D0();                                                                                                                                        // 0x000000014005F3D0
int sub_000000014157A6F0(unsigned long long nOptions, char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, sub_00000001407E4DB0_Args args); // 0x000000014157A6F0
// iblis: differs the formatter takes options, buffer, count, format, locale and the argument list; the other declaration was generated from a tail call that only forwards them

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
struct String_1407E4900;
String_1407E4900* sub_00000001407E4900(String_1407E4900* pString, const char* pText);          // 0x00000001407E4900
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared); // 0x000000014061D0E0

inline int sub_00000001407E4DB0_Format(char* pBuffer, unsigned long long nCount, const char* pFormat, sub_00000001407E4DB0_Args args)
{
    int nResult = sub_000000014157A6F0(*static_cast<unsigned long long*>(sub_000000014005F3D0()) | 1, pBuffer, nCount, pFormat, g_0000000141E2A1F0, args);
    return nResult < 0 ? -1 : nResult;
}

// 0x00000001407E4DB0
SharedRef_0000000140614050* sub_00000001407E4DB0(SharedRef_0000000140614050* pOut, const char* pFormat, ...)
{
    char aBuffer[0xC80];
    sub_00000001407E4DB0_Args args;
    __va_start(&args, pFormat);
    sub_00000001407E4DB0_Format(aBuffer, 0xC7F, pFormat, args);
    aBuffer[0xC7F] = 0;
    pOut->pShared = nullptr;
    if (aBuffer[0])
    {
        SharedRef_0000000140614050 tTemp;
        SharedRef_0000000140614050* pTemp = reinterpret_cast<SharedRef_0000000140614050*>(sub_00000001407E4900(reinterpret_cast<String_1407E4900*>(&tTemp), aBuffer));
        Shared_0000000140614050* pSwap = pOut->pShared;
        pOut->pShared = pTemp->pShared;
        pTemp->pShared = pSwap;
        sub_000000014061D0E0(pTemp, nullptr);
        Shared_0000000140614050* pShared = tTemp.pShared;
        if (pShared && ((*(std::atomic<int>*)(&pShared->nRefs))--) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
    return pOut;
}
