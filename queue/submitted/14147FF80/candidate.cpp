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
// ATL's conversion from narrow to wide text.
struct CA2WEX
{
    wchar_t* m_psz;                             // 0x00
    wchar_t m_szBuffer[260];                       // 0x08

    __forceinline CA2WEX(const char* psz) : m_psz(m_szBuffer) { Init(psz); }
    void Init(const char* psz);   // 0x0000000141478670
    __forceinline operator wchar_t*() const { return m_psz; }
    __forceinline ~CA2WEX()
    {
        if (m_psz != m_szBuffer)
            free(m_psz);
    }
};
__forceinline String_0000000140B472D0 MakeWide(const wchar_t* sz) { return String_0000000140B472D0(sz, Length(sz)); }
__forceinline String_1400357E0 MakeText(const char* sz) { return String_1400357E0(sz, Length(sz)); }
__forceinline String_0000000140B472D0 Widen(const String_1400357E0& t) { return MakeWide(CA2WEX(t.pData)); }
__forceinline String_1400357E0 Narrow(const String_0000000140B472D0& t) { return MakeText(CW2AEX(t.pData)); }
struct HKEY__;
extern "C" __declspec(dllimport) long __stdcall RegQueryValueExW(HKEY__* hKey, const wchar_t* szName, unsigned long* pReserved, unsigned long* pType, unsigned char* pData, unsigned long* pSize);   // 0x000000014154E138
extern "C" __declspec(dllimport) long __stdcall RegOpenKeyExA(HKEY__* hKey, const char* szPath, unsigned long nOptions, unsigned long nAccess, HKEY__** phKey);   // 0x000000014154E050
extern "C" __declspec(dllimport) long __stdcall RegCloseKey(HKEY__* hKey);   // 0x000000014154E090
__forceinline HKEY__* LocalMachine() { return reinterpret_cast<HKEY__*>(static_cast<long long>(static_cast<int>(0x80000002))); }
// An empty path is the part itself, and that key stays open.
__forceinline bool Open(const String_1400357E0& tPath, HKEY__*& hKey)
{
    if (tPath.nSize == 0)
    {
        hKey = LocalMachine();
        return true;
    }
    return RegOpenKeyExA(LocalMachine(), tPath.pData, 0, 1, &hKey) == 0;
}
// The text of a value under a path of the local machine's part of the registry, or the default when there is none.
// The first argument, the part to look in, is always the local machine's, and the retail build has the number in its place.
// 0x000000014147FF80
String_1400357E0 sub_000000014147FF80(HKEY__*, const String_1400357E0& tName, const String_1400357E0& tDefault, const String_1400357E0& tPath)
{
    String_1400357E0 tResult(tDefault.pData, tDefault.nSize);
    HKEY__* hKey;
    if (Open(tPath, hKey))
    {
        unsigned long nType = 1;
        unsigned long nSize = 0x800;
        wchar_t szData[0x400] = {};
        const long nError = RegQueryValueExW(hKey, Widen(tName).pData, nullptr, &nType, reinterpret_cast<unsigned char*>(szData), &nSize);
        if (nError == 0)
            Move(tResult, Narrow(MakeWide(szData)));
        if (tPath.nSize != 0)
            RegCloseKey(hKey);
    }
    return tResult;
}
