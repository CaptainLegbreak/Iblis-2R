#include <string.h>

extern "C" const char* __cdecl FOG_GetReturnAddress();   // 0x000000014074FF70
void FOG_DisplayHalt(int nCategory, const char* szMessage, const char* pReturnAddress, int nLine);   // 0x000000014074FB60
extern "C" [[noreturn]] void __cdecl exit(int nCode);   // 0x00000001414E7F88
#define D2_ASSERT(expr) if (!(expr)) { FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0); exit(-1); }

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_000000014075F420(const char* szFormat, ...);   // 0x000000014075F420

long long common_time(long long* pTime);   // 0x00000001414E7F94
struct tm;
tm* sub_00000001414FC688(const long long* pTime);   // 0x00000001414FC688
unsigned long long strftime(char* szBuffer, unsigned long long nSize, const char* szFormat, const tm* pTime);   // 0x00000001414FC370
int isspace(int c);   // 0x00000001414F2580

extern const char* g_0000000141C1A560;   // 0x0000000141C1A560
extern char g_0000000141E09440[0x104];   // 0x0000000141E09440
extern unsigned long long g_0000000141E09D80;   // 0x0000000141E09D80
extern const char g_debug[];   // 0x0000000141568C30

struct CpuInfo_140B3E780
{
    char aUnk0x00[0x40];                    // 0x00
    char aBrand[0x30];                     // 0x40
    char aUnk0x70[0x08];                    // 0x70
};
int sub_0000000140B3E780(CpuInfo_140B3E780* pInfo);   // 0x0000000140B3E780
void sub_0000000140B3E910(int* pVendor);   // 0x0000000140B3E910
int sub_0000000140B3B3D0(void* pThis, char* pBuffer, unsigned long long nBufferSize);   // 0x0000000140B3B3D0
unsigned long long sub_0000000140B3B480(char* szPath);   // 0x0000000140B3B480

struct addrinfo
{
    int nFlags;                             // 0x00
    int nFamily;                            // 0x04
    int nType;                              // 0x08
    int nProtocol;                          // 0x0C
    unsigned long long nAddress;            // 0x10
    char* szName;                           // 0x18
    void* pAddress;                         // 0x20
    addrinfo* pNext;                        // 0x28
};
struct SocketAddress
{
    unsigned short nFamily;                 // 0x00
    unsigned short nPort;                   // 0x02
    unsigned int nIp;                       // 0x04
};
extern "C" __declspec(dllimport) int __stdcall gethostname(char* szName, int nSize);
extern "C" __declspec(dllimport) int __stdcall getaddrinfo(const char* szNode, const char* szService, const addrinfo* pHints, addrinfo** ppResult);
extern "C" __declspec(dllimport) void __stdcall freeaddrinfo(addrinfo* pResult);
extern "C" __declspec(dllimport) int __stdcall GetComputerNameW(wchar_t* szName, unsigned long* pnSize);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned long dwFlags, const wchar_t* szWide,
    int nWide, char* szNarrow, int nNarrow, const char* szDefault, int* pbUsedDefault);

// An address: nothing, an IPv4 or IPv6 address, or a name.
struct Value_1407AB440
{
    void* pText;                            // 0x00: the name, or the address itself
    void* p0008;                            // 0x08
    unsigned int nKind;                     // 0x10
    unsigned int n0014;

    ~Value_1407AB440()
    {
        if (nKind == 3)
        {
            void* const p = pText;
            if (p)
                sub_0000000140B3AC60()->Free(p);
        }
    }
};
char* sub_00000001407AB6A0(char* szOut, const Value_1407AB440* pAddress);   // 0x00000001407AB6A0

inline void SStrCopySafe(char* szDest, const char* szSource, unsigned long long nSize)
{
    const unsigned long long nSourceLength = strlen(szSource);
    const unsigned long long nLength = nSourceLength < nSize - 1 ? nSourceLength : nSize - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}

// The processor's name from CPUID, without the blanks before it.
inline void OsGetProcessorDesc(char* szName, unsigned int nSize)
{
    CpuInfo_140B3E780 tInfo;
    if (sub_0000000140B3E780(&tInfo))
    {
        const char* p = tInfo.aBrand;
        while (isspace(*p))
            ++p;
        SStrCopySafe(szName, p, nSize);
        return;
    }
    SStrCopySafe(szName, "(UNKNOWN)", nSize);
}

// Cuts a path off behind its last separator; one that has none, or only the root's, is cut to the root.
__forceinline void OsPathStripFilename(char* szPath)
{
    char* pEnd = szPath;
    char* p = szPath;
    int c = *p++;
    while (c)
    {
        if (c == '/' || c == '\\')
            pEnd = p;
        c = *p++;
    }
    if (pEnd != szPath)
    {
        char* const pRoot = szPath + sub_0000000140B3B480(szPath);
        if (pEnd < pRoot)
        {
            *pRoot = 0;
            return;
        }
    }
    *pEnd = 0;
}
__forceinline void OsGetExeFolder(char* szPath, unsigned int nSize)
{
    sub_0000000140B3B3D0(nullptr, szPath, nSize);
    OsPathStripFilename(szPath);
}

// This machine's own IPv4 address, or none.
__forceinline Value_1407AB440 LocalAddress()
{
    Value_1407AB440 tAddress = {};
    char szHost[256];
    gethostname(szHost, sizeof(szHost));
    addrinfo* pResult;
    if (!getaddrinfo(szHost, nullptr, nullptr, &pResult))
    {
        for (addrinfo* p = pResult; p; p = p->pNext)
        {
            if (p->nFamily == 2)
            {
                // non-original: a struct of one member; it decides which register the address is kept in.
                struct { const SocketAddress* v; } tSocket = { (const SocketAddress*)p->pAddress };
                tAddress.nKind = 1;
                *(unsigned int*)&tAddress = tSocket.v->nIp;
                break;
            }
        }
        freeaddrinfo(pResult);
    }
    return tAddress;
}

inline int OsGetComputerName(char* szName, unsigned int* pnSize)
{
    wchar_t wszName[16];
    unsigned long nWide = 16;
    if (!GetComputerNameW(wszName, &nWide))
        return 0;
    *pnSize = WideCharToMultiByte(65001, 0, wszName, nWide, szName, *pnSize - 1, nullptr, nullptr);
    szName[*pnSize] = 0;
    return *pnSize != 0;
}

// Writes what the machine is to the log: the time, the processor, the memory, the program's folder and the network name.
// 0x000000014074CBB0
void sub_000000014074CBB0()
{
    sub_000000014075F420("------------------------------------------------------");
    char szText[4096];
    {
        const long long nTime = common_time(nullptr);
        strftime(szText, sizeof(szText), "%Y-%m-%d %H:%M:%S", sub_00000001414FC688(&nTime));
    }
    sub_000000014075F420("%s", szText);
    sub_000000014075F420("%s running under %s", g_0000000141C1A560, g_0000000141E09440);
    const char* aVendors[4] = { "Unknown", "Intel", "AMD", "Unknown" };
    char szProcessor[256] = "Unknown";
    {
        int nVendor;
        sub_0000000140B3E910(&nVendor);
        OsGetProcessorDesc(szProcessor, sizeof(szProcessor));
        D2_ASSERT(nVendor <= 3);
        sub_000000014075F420("Vendor:  %s", aVendors[nVendor]);
        sub_000000014075F420("Description: %s", szProcessor);
    }
    sub_000000014075F420("Total Physical Memory: %.2fMB", (float)g_0000000141E09D80 / 1048576.0f);
    char szPath[272];
    OsGetExeFolder(szPath, 260);
    sub_000000014075F420("Application Path: %s", szPath);
    {
        char szAddress[64];
        sub_000000014075F420("Local IP: %s", sub_00000001407AB6A0(szAddress, &(const Value_1407AB440&)LocalAddress()));
    }
    unsigned int nSize = sizeof(szText);
    if (!OsGetComputerName(szText, &nSize))
        szText[0] = 0;
    sub_000000014075F420("Computer name: %s", szText);
    sub_000000014075F420("------------------------------------------------------");
    sub_000000014075F420(g_debug);
}
