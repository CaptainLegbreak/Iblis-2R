// Adapted from Iblis-Codex's ERRORMANAGER_LogSystemInfo (1.14d 0x004076B0, Source/Fog/Src/ErrorManager.cpp).
// D2R logs a formatted time, the processor vendor and description, and the local IP through blz helpers.

typedef long long time_t;
template <typename TimeType>
TimeType __cdecl common_time(TimeType* const pResult);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
    void (*pReserved10[2])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);                    // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct D2NetAddressStrc
{
    void* pData;
    long long nUnknown;
    int nType;

    ~D2NetAddressStrc()
    {
        if (nType == 3 && pData)
        {
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pData);
        }
    }
};

struct D2NetAddressTextStrc
{
    char szText[0x40];

    const char* GetText() const
    {
        return szText;
    }
};

void LOGMANAGER_WriteLogLine(const char* szFormat, ...);   // 0x0000000140A21B90
// iblis: differs the log line takes a format and arguments
int sub_000000014120D730(char* szBuffer, unsigned long long nSize, const char* szFormat, time_t nTime);   // 0x000000014120D730
int sub_000000014120DDA0(char* szPath, unsigned long nSize);   // 0x000000014120DDA0
int sub_000000014120E440(char* szName, unsigned long* pSize);   // 0x000000014120E440
void sub_000000014120E890(char* szDescription, int nSize);   // 0x000000014120E890
void sub_000000014120E9D0(int* pVendor);   // 0x000000014120E9D0
D2NetAddressStrc sub_0000000140D290D0(int nUnknown1, int nUnknown2);   // 0x0000000140D290D0
const char* sub_0000000140D282D0(D2NetAddressTextStrc* pText, const D2NetAddressStrc& tAddress);   // 0x0000000140D282D0

extern const char gszEmptyAssertText[];   // 0x0000000141CB7F00
extern const char* gszProductName;   // 0x0000000142684410
extern unsigned long long gnTotalPhysicalMemory;   // 0x00000001434C1DF8
extern char gszOsName[];   // 0x00000001434C1E00

// 0x00000001409E3E80
void ERRORMANAGER_LogSystemInfo()
{
    LOGMANAGER_WriteLogLine("------------------------------------------------------");

    char szTime[0x1000];
    sub_000000014120D730(szTime, sizeof(szTime), "%Y-%m-%d %H:%M:%S", common_time<time_t>(nullptr));
    LOGMANAGER_WriteLogLine("%s", szTime);

    LOGMANAGER_WriteLogLine("%s running under %s", gszProductName, gszOsName);

    const char* aVendors[] = { "Unknown", "Intel", "AMD", "Unknown" };
    char szDescription[0x100] = "Unknown";
    int nVendor;
    sub_000000014120E9D0(&nVendor);
    sub_000000014120E890(szDescription, sizeof(szDescription));
    LOGMANAGER_WriteLogLine("Vendor:  %s", aVendors[nVendor]);
    LOGMANAGER_WriteLogLine("Description: %s", szDescription);

    LOGMANAGER_WriteLogLine("Total Physical Memory: %.2fMB", (float)gnTotalPhysicalMemory / 1048576.0f);

    char szPath[0x104];
    sub_000000014120DDA0(szPath, sizeof(szPath));
    LOGMANAGER_WriteLogLine("Application Path: %s", szPath);

    D2NetAddressTextStrc tAddressText;
    LOGMANAGER_WriteLogLine("Local IP: %s", sub_0000000140D282D0(&tAddressText, sub_0000000140D290D0(0, 0)));

    unsigned long nSize = sizeof(szTime);
    if (!sub_000000014120E440(szTime, &nSize))
    {
        szTime[0] = 0;
    }
    LOGMANAGER_WriteLogLine("Computer name: %s", szTime);

    LOGMANAGER_WriteLogLine("------------------------------------------------------");
    LOGMANAGER_WriteLogLine(gszEmptyAssertText);
}
