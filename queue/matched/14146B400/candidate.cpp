// Builds the service's three endpoint URLs (/data, /flowrules, /health) from the config, notes whether the data URL
// differs from the config's base URL, and whether all three URLs are set.
extern "C" int __cdecl memcmp(const void* p1, const void* p2, unsigned long long n);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_140118C00
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_140118C00() {}
    __forceinline String_140118C00(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength);
    }
    ~String_140118C00()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    __forceinline int Compare(const char* szOther, unsigned long long nOtherLength) const
    {
        unsigned long long nCount = nOtherLength < nSize ? nOtherLength : nSize;
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original, no code: an empty loop, it only settles registers or operand order (ordinary forms were tried first)
        int nResult = nCount ? memcmp(pData, szOther, nCount) : 0;
        if (nResult)
            return nResult;
        return (int)nSize - (int)nOtherLength;
    }
};

struct Config_14146B400
{
    char pad000[0xD0];
    String_140118C00 tBaseUrl;              // 0x0D0
};
void sub_000000014146AB70(String_140118C00* pUrl, const Config_14146B400* pConfig, const String_140118C00& tPath, bool bData);   // 0x000000014146AB70

struct Endpoints_14146B400
{
    String_140118C00 tData;                 // 0x00
    String_140118C00 tFlowRules;            // 0x28
    String_140118C00 tHealth;               // 0x50
    bool bCustomData;                       // 0x78
    bool bComplete;                         // 0x79

    Endpoints_14146B400(const Config_14146B400* pConfig);
};

// 0x000000014146B400
Endpoints_14146B400::Endpoints_14146B400(const Config_14146B400* pConfig)
{
    sub_000000014146AB70(&tData, pConfig, String_140118C00("/data", 5), true);
    sub_000000014146AB70(&tFlowRules, pConfig, String_140118C00("/flowrules", 10), false);
    sub_000000014146AB70(&tHealth, pConfig, String_140118C00("/health", 7), false);
    bCustomData = tData.Compare(pConfig->tBaseUrl.pData, pConfig->tBaseUrl.nSize) != 0;
    bComplete = tData.nSize && tFlowRules.nSize && tHealth.nSize;
}
