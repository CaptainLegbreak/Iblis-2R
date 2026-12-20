struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

extern "C" __declspec(dllimport) int __stdcall GetComputerNameW(wchar_t* lpBuffer, unsigned long* nSize);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr, int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nCount);

// Returns this computer's name as a UTF-8 string, or an empty string when it can't be read.
// 0x0000000141378B80
String_140035890* sub_0000000141378B80(String_140035890* pResult)
{
    wchar_t aName[256];
    unsigned long nNameSize = 0xFF;
    if (!GetComputerNameW(aName, &nNameSize))
    {
        sub_000000014005CDA0(pResult, g_00000001415F6C40, 0);
        return pResult;
    }

    unsigned long long nLength = WideCharToMultiByte(0xFDE9, 0, aName, nNameSize, 0, 0, 0, 0);
    String_140035890 tName;
    sub_000000014005CEC0(&tName, nLength);
    if (nLength)
        memset(tName.pData, 0, nLength);
    tName.pData[(int)nLength] = 0;
    tName.nSize = nLength;
    WideCharToMultiByte(0xFDE9, 0, aName, nNameSize, tName.pData, (int)nLength, 0, 0);

    if (!(tName.nCapacity & 0x8000000000000000ull))
    {
        pResult->pData = tName.pData;
        pResult->nSize = tName.nSize;
        pResult->nCapacity = tName.nCapacity & 0x7FFFFFFFFFFFFFFFull;
        tName.nSize = 0;
        tName.pData = tName.aBuffer;
        tName.nCapacity = 0x800000000000000Full;
        tName.aBuffer[0] = 0;
    }
    else
    {
        sub_000000014005CDA0(pResult, tName.pData, tName.nSize);
    }
    return pResult;
}
