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
inline void* operator new(unsigned long long, void* p) noexcept { return p; }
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
    __forceinline String_1400357E0(String_1400357E0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.nSize = 0;
            other.pData = other.aBuffer;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, other.pData, other.nSize);
    }
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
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


struct StringHashTable_1412B8DF0;
StringHashTable_1412B8DF0* sub_0000000141457E00(StringHashTable_1412B8DF0* pMap, const StringHashTable_1412B8DF0* pOther);   // 0x0000000141457E00
// A request's headers by name.
struct Headers
{
    char a00[0x20];

    __forceinline Headers(const Headers& t) { sub_0000000141457E00(reinterpret_cast<StringHashTable_1412B8DF0*>(this), reinterpret_cast<const StringHashTable_1412B8DF0*>(&t)); }
    String_1400357E0& sub_0000000141460340(const String_1400357E0& tKey);   // 0x0000000141460340
};
// The parts of a body.
struct Parts
{
    const String_1400357E0* pData;              // 0x00
    unsigned long long nCount;                  // 0x08
};
String_1400357E0 sub_0000000141471200(const Headers& tHeaders, const Parts& tParts);   // 0x0000000141471200
// iblis: differs the string class goes by its longer name in this unit

// What stands between a body's parts.
static const char* const g_szBoundary = "telem-boundary";
extern "C" __declspec(thread) int _Init_thread_epoch;
// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and isn't equal:
// the compiler moves the block behind the guard to the end of the function, where the retail build's profile kept it in place. It knows
// the block by the header's plain name, so the two helpers stand in a namespace here. The destructor at exit is 0x000000014154D2F0.
namespace crt
{
void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_000000014154D2F0();   // 0x000000014154D2F0
extern int g_0000000142533170;   // 0x0000000142533170
extern String_1400357E0 g_0000000142533178;   // 0x0000000142533178
// iblis: differs its destructor reads only the first member
// The type of a body in several parts, built on first use.
__forceinline const String_1400357E0& GetType()
{
    if (g_0000000142533170 > _Init_thread_epoch)
    {
        crt::_Init_thread_header(&g_0000000142533170);
        if (g_0000000142533170 == -1)
        {
            new (&g_0000000142533178) String_1400357E0(static_cast<String_1400357E0&&>(String_1400357E0("multipart/mixed; boundary=\"", 27).append(g_szBoundary, Length(g_szBoundary)).append("\"", 1)));
            atexit(sub_000000014154D2F0);
            crt::_Init_thread_footer(&g_0000000142533170);
        }
    }
    return g_0000000142533178;
}
// A request whose body is made of several parts.
struct Request_141470FF0
{
    int n00;                                    // 0x00
    String_1400357E0 tPath;                     // 0x08
    Headers tHeaders;                           // 0x30
    String_1400357E0 tBody;                     // 0x50

    Request_141470FF0(const void* pUnused, const String_1400357E0& tPath, const Headers& tHeaders, const Parts& tParts);
};

// 0x0000000141470FF0
Request_141470FF0::Request_141470FF0(const void* pUnused, const String_1400357E0& tPath, const Headers& tHeaders, const Parts& tParts)
    : n00(0), tPath(tPath.pData, tPath.nSize), tHeaders(tHeaders), tBody(sub_0000000141471200(tHeaders, tParts))
{
    const String_1400357E0& s_tType = GetType();
    this->tHeaders.sub_0000000141460340(String_1400357E0("Content-Type", 12)).assign(s_tType.pData, s_tType.nSize);
}
