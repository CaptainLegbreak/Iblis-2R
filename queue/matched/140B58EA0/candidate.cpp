#include <cstdarg>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageW(unsigned long dwFlags, const void* pSource, unsigned long dwMessageId,
    unsigned long dwLanguageId, wchar_t* pBuffer, unsigned long nSize, va_list* pArguments);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned long dwFlags, const wchar_t* pWide, int nWide,
    char* pMultiByte, int nMultiByte, const char* pDefaultChar, int* pUsedDefaultChar);

// One module that holds the message texts of an error facility.
struct MSGSRC
{
    unsigned short facility;                // 0x00
    void* module;                           // 0x08
    MSGSRC* next;                           // 0x10
};
struct ErrorStatics_140B578A0
{
    _RTL_SRWLOCK tLock;                     // 0x00
    MSGSRC* pSources;                       // 0x08
    int bInitialized;                       // 0x10
};
ErrorStatics_140B578A0* sub_0000000140B578A0();   // 0x0000000140B578A0
// iblis: differs the caller reads the lock and the list behind the pointer
void sub_0000000140B57A30(int nFacility);   // 0x0000000140B57A30

inline void RegisterModules()
{
    sub_0000000140B57A30(0x510);
    sub_0000000140B57A30(0x876);
    sub_0000000140B57A30(0x878);
}
inline void* FindMessageModule(int nError)
{
    ErrorStatics_140B578A0* pStatics = sub_0000000140B578A0();
    AcquireSRWLockExclusive(&pStatics->tLock);
    if (!pStatics->bInitialized)
    {
        pStatics->bInitialized = 1;
        RegisterModules();
    }
    const unsigned short nFacility = (unsigned short)(((unsigned int)nError >> 16) & 0xFFF);
    void* pModule = nullptr;
    MSGSRC* pSource = pStatics->pSources;
    while (pSource && pSource->facility != nFacility)
        pSource = pSource->next;
    if (pSource)
        pModule = pSource->module;
    ReleaseSRWLockExclusive(&pStatics->tLock);
    return pModule;
}
inline bool IsStormError(int nError)
{
    return (nError & 0x80000000) && ((unsigned int)(nError & 0x7FFF0000) >> 16) == 0x510;
}

// Writes the text of an error code, from the module that belongs to its facility or from the system, as UTF-8.
// 0x0000000140B58EA0
bool sub_0000000140B58EA0(int nError, char* szBuffer, int nBuffer, ...)
{
    void* pModule = FindMessageModule(nError);
    szBuffer[0] = 0;
    va_list pArguments;
    va_start(pArguments, nBuffer);
    unsigned long dwFlags = pModule ? 0x800 : 0x1000;
    if (!IsStormError(nError))
        dwFlags |= 0x200;
    wchar_t wszText[0x800];
    const unsigned long nLength = FormatMessageW(dwFlags, pModule, nError, 0x409, wszText, 0x800, &pArguments);
    va_end(pArguments);
    if (nLength == 0)
        return false;
    return WideCharToMultiByte(65001, 0, wszText, -1, szBuffer, nBuffer, nullptr, nullptr) != 0;
}
