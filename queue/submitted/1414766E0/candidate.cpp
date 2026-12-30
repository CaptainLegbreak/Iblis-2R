// iblis: std:c++17
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
__forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
     __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline String_1400357E0(const char* sz) { sub_000000014005CDB0(this, sz, Length(sz)); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline String_1400357E0(String_1400357E0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, other.pData, other.nSize);
    }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    __forceinline char* end() { return pData + nSize; }
    __forceinline void push_back(char c)
    {
        const unsigned long long nNew = nSize + 1;
        reserve(nNew);
        *end() = c;
        pData[nNew] = 0;
        nSize = nNew;
    }
};
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
__forceinline void Move(String_1400357E0& t, const String_1400357E0& tFrom) { reinterpret_cast<String_14007A040&>(t).MoveFrom(reinterpret_cast<String_14007A040&>(const_cast<String_1400357E0&>(tFrom))); }
extern "C" void __cdecl free(void* pMemory);   // 0x00000001414E8158
// iblis: differs the C library's own prototype
struct Array_A2CEF0;
extern "C" unsigned long long wcslen(const wchar_t* sz);
#pragma intrinsic(wcslen)
__forceinline unsigned long long Length(const wchar_t* sz) { return *sz ? wcslen(sz) : 0; }
void sub_00000001409B9FE0(Array_A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x00000001409B9FE0
struct String_0000000140B472D0
{
    wchar_t* pData;                             // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    wchar_t aBuffer[16];                        // 0x18

    __forceinline String_0000000140B472D0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    __forceinline String_0000000140B472D0(const wchar_t* pText, unsigned long long nLength) { sub_00000001409B9FE0(reinterpret_cast<Array_A2CEF0*>(this), pText, nLength); }
    __forceinline ~String_0000000140B472D0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};
// ATL's conversion from wide to narrow text.
struct CW2AEX
{
    char* m_psz;                                // 0x00
    char m_szBuffer[260];                       // 0x08

    __forceinline CW2AEX(const wchar_t* psz) : m_psz(m_szBuffer) { Init(psz); }
    void Init(const wchar_t* psz);   // 0x0000000141478890
    __forceinline operator char*() const { return m_psz; }
    __forceinline ~CW2AEX()
    {
        if (m_psz != m_szBuffer)
            free(m_psz);
    }
};
__forceinline String_0000000140B472D0 MakeWide(const wchar_t* sz) { return String_0000000140B472D0(sz, Length(sz)); }
__forceinline String_1400357E0 MakeText(const char* sz) { return String_1400357E0(sz, Length(sz)); }
__forceinline String_1400357E0 Narrow(const String_0000000140B472D0& t) { return MakeText(CW2AEX(t.pData)); }
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct GUID { unsigned long nData1; unsigned short nData2; unsigned short nData3; unsigned char aData4[8]; };
extern const GUID g_0000000141555210;   // 0x0000000141555210
extern const GUID g_0000000141555230;   // 0x0000000141555230
struct HINSTANCE__;
extern "C" __declspec(dllimport) HINSTANCE__* __stdcall LoadLibraryA(const char* szName);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE__* hModule, const char* szName);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__* hModule);
extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void* pMemory);
int sub_00000001414F9BFC(unsigned long long* pnNeeded, wchar_t* pBuffer, unsigned long long nBuffer, const wchar_t* szName);   // 0x00000001414F9BFC
// iblis: differs it is _wgetenv_s, here with its arguments
extern "C" void* __cdecl memset(void* p, int n, unsigned long long nSize);
__forceinline void* operator new[](unsigned long long nSize) 
{
    IAllocator* const pAllocator = GetAllocator();
    if (nSize == 0)
        nSize = 1;
    return pAllocator->Allocate(nSize, 0x10);
}
__forceinline void operator delete[](void* p) noexcept
{
    IAllocator* const pAllocator = GetAllocator();
    if (p)
        pAllocator->Free(p);
}
// Ends a path with a backslash.
__forceinline void AddSlash(String_1400357E0& tPath)
{
    if (*(tPath.end() - 1) != '\\')
        tPath.push_back('\\');
}
// The machine's or the user's folder for a program's files, with a backslash at the end.
// 0x00000001414766E0
String_1400357E0 sub_00000001414766E0(bool bCommon)
{
    String_1400357E0 tResult;
    wchar_t aBuffer[0x105] = {};
    wchar_t* szFolder = aBuffer;
    if (HINSTANCE__* const hShell = LoadLibraryA("shell32.dll"))
    {
        typedef long(__stdcall * KnownFn)(const GUID& tFolder, unsigned long nFlags, void* hToken, wchar_t** pszPath);
        if (const KnownFn pfn = reinterpret_cast<KnownFn>(GetProcAddress(hShell, "SHGetKnownFolderPath")))
        {
            pfn(bCommon ? g_0000000141555210 : g_0000000141555230, 0x400, nullptr, &szFolder);
            if (!szFolder)
                szFolder = aBuffer;
        }
        FreeLibrary(hShell);
    }
    if (!*szFolder)
    {
        if (HINSTANCE__* const hFolder = LoadLibraryA("shfolder.dll"))
        {
            typedef long(__stdcall * FolderFn)(void* hWnd, int nFolder, void* hToken, unsigned long nFlags, wchar_t* szPath);
            if (const FolderFn pfn = reinterpret_cast<FolderFn>(GetProcAddress(hFolder, "SHGetFolderPathW")))
                pfn(nullptr, bCommon ? 0x2b : 0x1a, nullptr, 0, aBuffer);
            FreeLibrary(hFolder);
        }
    }
    unsigned long long nNeeded = 0;
    unsigned long long nAllocated = 0;
    if (!*szFolder)
    {
        const wchar_t* const szName = bCommon ? L"COMMONPROGRAMFILES" : L"LOCALAPPDATA";
        if (sub_00000001414F9BFC(&nNeeded, szFolder, 0x104, szName) == 0x22)
        {
            nAllocated = nNeeded + 1;
            szFolder = new wchar_t[nAllocated + 1];
            sub_00000001414F9BFC(&nNeeded, szFolder, nAllocated, szName);
        }
    }
    Move(tResult, Narrow(MakeWide(szFolder)));
    if (szFolder != aBuffer)
    {
        if (nAllocated)
            delete[] szFolder;
        else
            CoTaskMemFree(szFolder);
    }
    if (tResult.nSize != 0)
        AddSlash(tResult);
    AddSlash(tResult);
    return tResult;
}
