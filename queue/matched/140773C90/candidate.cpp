// Formats a message into a stack buffer and, when it is not empty, returns it as a new shared string object.
#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)
typedef char* sub_0000000140773C90_Args;
extern "C" void __cdecl __va_start(sub_0000000140773C90_Args* pArgs, ...);

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern void* g_0000000141D3AF40; // 0x0000000141D3AF40

void* sub_00000001400C5D20();                                                                                                                                        // 0x00000001400C5D20
int sub_00000001414F1794(unsigned long long nOptions, char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, sub_0000000140773C90_Args args); // 0x00000001414F1794
// iblis: differs the formatter takes options, buffer, count, format, locale and the argument list; the other declaration was generated from a tail call that only forwards them

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
struct String_1407737E0;
String_1407737E0* sub_00000001407737E0(String_1407737E0* pString, const char* pText);          // 0x00000001407737E0
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared); // 0x00000001405AD780

inline int sub_0000000140773C90_Format(char* pBuffer, unsigned long long nCount, const char* pFormat, sub_0000000140773C90_Args args)
{
    int nResult = sub_00000001414F1794(*static_cast<unsigned long long*>(sub_00000001400C5D20()) | 1, pBuffer, nCount, pFormat, g_0000000141D3AF40, args);
    return nResult < 0 ? -1 : nResult;
}

// 0x0000000140773C90
SharedRef_00000001405A5060* sub_0000000140773C90(SharedRef_00000001405A5060* pOut, const char* pFormat, ...)
{
    char aBuffer[0xC80];
    sub_0000000140773C90_Args args;
    __va_start(&args, pFormat);
    sub_0000000140773C90_Format(aBuffer, 0xC7F, pFormat, args);
    aBuffer[0xC7F] = 0;
    pOut->pShared = nullptr;
    if (aBuffer[0])
    {
        SharedRef_00000001405A5060 tTemp;
        SharedRef_00000001405A5060* pTemp = reinterpret_cast<SharedRef_00000001405A5060*>(sub_00000001407737E0(reinterpret_cast<String_1407737E0*>(&tTemp), aBuffer));
        Shared_00000001405A5060* pSwap = pOut->pShared;
        pOut->pShared = pTemp->pShared;
        pTemp->pShared = pSwap;
        sub_00000001405AD780(pTemp, nullptr);
        Shared_00000001405A5060* pShared = tTemp.pShared;
        if (pShared && ((*(std::atomic<int>*)(&pShared->nRefs))--) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pShared, 0);
            else
                sub_0000000140771F10(pShared, 0);
        }
    }
    return pOut;
}
