#include <intrin.h>

typedef void* HLOCAL;
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(unsigned long dwFlags, const void* lpSource,
    unsigned long dwMessageId, unsigned long dwLanguageId, char* lpBuffer, unsigned long nSize, void* Arguments);
extern "C" __declspec(dllimport) HLOCAL __stdcall LocalFree(HLOCAL hMem);

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

// A reference-counted string: the shared reference 0x1407E4900 fills from a C string.
struct String_1407E4900 : SharedRef_0000000140614050
{
    ~String_1407E4900()
    {
        Shared_0000000140614050* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};
String_1407E4900* sub_00000001407E4900(String_1407E4900* pString, const char* pText);   // 0x00000001407E4900

// The returned string adopts the reference.
struct Text_140808E10
{
    Shared_0000000140614050* pShared;
    explicit Text_140808E10(Shared_0000000140614050* p) : pShared(p) {}
    ~Text_140808E10();
};

// Returns the system message for the last error, without its trailing line breaks.
// 0x0000000140808E10
Text_140808E10 sub_0000000140808E10()
{
    char* pBuffer = nullptr;
    unsigned long nLength = FormatMessageA(0x1100, nullptr, GetLastError(), 0x400, (char*)&pBuffer, 0, nullptr);
    if (!pBuffer)
        return Text_140808E10(nullptr);
    while (nLength)
    {
        --nLength;
        char c = pBuffer[nLength];
        if (c != '\n' && c != '\r')
            break;
        pBuffer[nLength] = 0;
    }
    Shared_0000000140614050* pShared = nullptr;
    if (pBuffer && *pBuffer)
    {
        String_1407E4900 tText;
        String_1407E4900* pText = sub_00000001407E4900(&tText, pBuffer);
        pShared = pText->pShared;
        pText->pShared = nullptr;
        sub_000000014061D0E0(pText, nullptr);
    }
    LocalFree(pBuffer);
    return Text_140808E10(pShared);
}
