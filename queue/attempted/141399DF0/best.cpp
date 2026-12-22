// The folder the running program was started from, as UTF-8 (its full path up to the last backslash).
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(void* hModule, wchar_t* szFileName, unsigned long nSize);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct WideString_140A2CEF0
{
    wchar_t* pData;                 // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    wchar_t aBuffer[8];             // 0x18
};
void sub_0000000140A2CBF0(WideString_140A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x0000000140A2CBF0

struct WView_1413998E0
{
    const wchar_t* pData;
    unsigned long long nSize;
};
String_140035890* sub_00000001413998E0(String_140035890* pResult, const WView_1413998E0& tText);   // 0x00000001413998E0
// iblis: differs returns through the hidden result pointer

static const unsigned long long kLocal_141399DF0 = 0x8000000000000000ull;

namespace
{
__forceinline unsigned long long RFindBackslash_141399DF0(const char* pText, unsigned long long nSize, unsigned long long nPos)
{
    if (nSize != 0)
    {
        for (const char* pMatch = pText + (nPos < nSize - 1 ? nPos : nSize - 1);; --pMatch)
        {
            if (*pMatch == '\\')
                return (unsigned long long)(pMatch - pText);
            if (pMatch == pText)
                break;
        }
    }
    return (unsigned long long)-1;
}
}

// 0x0000000141399DF0
String_140035890 sub_0000000141399DF0()
{
    wchar_t szPath[0x104];
    memset(szPath, 0, sizeof(szPath));
    unsigned long nLength = GetModuleFileNameW(nullptr, szPath, 0x104);
    WideString_140A2CEF0 sWide;
    sub_0000000140A2CBF0(&sWide, szPath, nLength);
    String_140035890 sPath;
    sub_00000001413998E0(&sPath, *(const WView_1413998E0*)&sWide);
    if (!(sWide.nCapacity & kLocal_141399DF0))
    {
        void* pMemory = sWide.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    unsigned long long nSize = sPath.nSize;
    unsigned long long nPos = (unsigned long long)-1;
    if (nSize < nPos)
        nPos = nSize;
    nPos = RFindBackslash_141399DF0(sPath.pData, nSize, nPos);
    String_140035890 sResult;
    if (nPos != (unsigned long long)-1)
    {
        sub_000000014005CDA0(&sResult, sPath.pData, nPos < nSize ? nPos : nSize);
    }
    else if (!(sPath.nCapacity & kLocal_141399DF0))
    {
        sResult.nSize = nSize;
        sResult.pData = sPath.pData;
        sResult.nCapacity = sPath.nCapacity & ~kLocal_141399DF0;
        sPath.nSize = 0;
        sPath.nCapacity = 0x800000000000000Full;
        sPath.pData = sPath.aBuffer;
        sPath.aBuffer[0] = 0;
    }
    else
    {
        sub_000000014005CDA0(&sResult, sPath.pData, nSize);
    }
    if (!(sPath.nCapacity & kLocal_141399DF0))
    {
        void* pMemory = sPath.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    return sResult;
}
