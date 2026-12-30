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
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    __forceinline String_1400357E0& append(const String_1400357E0& t) { return append(t.pData, t.nSize); }
    __forceinline String_1400357E0& assign(const String_1400357E0& t) { return assign(t.pData, t.nSize); }
    __forceinline String_1400357E0& replace(unsigned long long nPos, unsigned long long nCount, const char* pSrc, unsigned long long nSrc);
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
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
struct String_14009FF10;
String_14009FF10* sub_000000014009FF10(String_14009FF10* pThis, unsigned long long nPos, unsigned long long nCount, const char* pSrc, unsigned long long nSrc);   // 0x000000014009FF10
__forceinline String_1400357E0& String_1400357E0::replace(unsigned long long nPos, unsigned long long nCount, const char* pSrc, unsigned long long nSrc)
{
    return *reinterpret_cast<String_1400357E0*>(sub_000000014009FF10(reinterpret_cast<String_14009FF10*>(this), nPos, nCount, pSrc, nSrc));
}
unsigned long long sub_000000014005F000(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F000
String_1400357E0 sub_000000014146F0F0(const char* szFormat, ...);   // 0x000000014146F0F0
extern const char g_0000000141568C30[];   // 0x0000000141568C30
struct HKEY__;
// A key of the registry.
struct Registry_14147F720
{
    HKEY__* hKey;                               // 0x00

    String_1400357E0 sub_000000014147F720();
    String_1400357E0 sub_000000014147FC10(const String_1400357E0& tName, const String_1400357E0& tDefault);   // 0x000000014147FC10
    __forceinline String_1400357E0 Build();
    __forceinline String_1400357E0 Pack();
    unsigned long sub_000000014147FE40(const String_1400357E0& tName) const;   // 0x000000014147FE40
};
#define TEXT(sz) String_1400357E0(sz, sizeof(sz) - 1)
#define NOTHING String_1400357E0(g_0000000141568C30, 0)

__forceinline String_1400357E0 Registry_14147F720::Build() { return sub_000000014147FC10(TEXT("CurrentBuildNumber"), NOTHING); }
__forceinline String_1400357E0 Registry_14147F720::Pack() { return sub_000000014147FC10(TEXT("CSDVersion"), NOTHING); }
// The version of Windows, as the registry has it: "10.0.19045", or "6.1.7601-SP1.1130" with a service pack.
// 0x000000014147F720
String_1400357E0 Registry_14147F720::sub_000000014147F720()
{
    String_1400357E0 tVersion;
    if (hKey)
    {
        const int nMajor = sub_000000014147FE40(TEXT("CurrentMajorVersionNumber"));
        if (nMajor > 0)
        {
            tVersion.append(sub_000000014146F0F0("%lu", nMajor));
            tVersion.append(".", 1);
            const int nMinor = sub_000000014147FE40(TEXT("CurrentMinorVersionNumber"));
            tVersion.append(sub_000000014146F0F0("%lu", nMinor));
        }
        else
            Move(tVersion, sub_000000014147FC10(TEXT("CurrentVersion"), NOTHING));
        tVersion.append(".", 1);
        tVersion.append(Build());
        String_1400357E0&& tPack = Pack();
        if (tPack.nSize != 0)
        {
            const unsigned long long nAt = sub_000000014005F000(tPack.pData, tPack.nSize, "Service Pack ", 0, 13);
            if (nAt != static_cast<unsigned long long>(-1))
                tPack.assign(tPack.replace(nAt, 13, "SP", 2));
            tVersion.append("-", 1);
            tVersion.append(tPack);
            Move(tPack, sub_000000014147FC10(TEXT("CSDBuildNumber"), NOTHING));
            if (tPack.nSize != 0)
            {
                tVersion.append(".", 1);
                tVersion.append(tPack);
            }
        }

    }
    return tVersion;
}
