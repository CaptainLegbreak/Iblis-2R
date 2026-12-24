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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_14008DCB0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_14008DCB0() {}
    __forceinline String_14008DCB0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength);
    }
    ~String_14008DCB0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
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

struct Config_1414F9A30
{
    char pad000[0xD0];
    String_14008DCB0 tBaseUrl;              // 0x0D0
};
void sub_00000001414F91A0(String_14008DCB0* pUrl, const Config_1414F9A30* pConfig, const String_14008DCB0& tPath, bool bData);   // 0x00000001414F91A0

struct Endpoints_1414F9A30
{
    String_14008DCB0 tData;                 // 0x00
    String_14008DCB0 tFlowRules;            // 0x28
    String_14008DCB0 tHealth;               // 0x50
    bool bCustomData;                       // 0x78
    bool bComplete;                         // 0x79

    Endpoints_1414F9A30(const Config_1414F9A30* pConfig);
};

// 0x00000001414F9A30
Endpoints_1414F9A30::Endpoints_1414F9A30(const Config_1414F9A30* pConfig)
{
    sub_00000001414F91A0(&tData, pConfig, String_14008DCB0("/data", 5), true);
    sub_00000001414F91A0(&tFlowRules, pConfig, String_14008DCB0("/flowrules", 10), false);
    sub_00000001414F91A0(&tHealth, pConfig, String_14008DCB0("/health", 7), false);
    bCustomData = tData.Compare(pConfig->tBaseUrl.pData, pConfig->tBaseUrl.nSize) != 0;
    bComplete = tData.nSize && tFlowRules.nSize && tHealth.nSize;
}
