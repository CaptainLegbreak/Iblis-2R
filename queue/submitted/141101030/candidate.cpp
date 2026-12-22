typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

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

struct String_0000000140BC1560
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    long long nCapacity;                            // 0x10
    char aBuffer[0x10];                             // 0x18
    String_0000000140BC1560(const char* szFormat, ...);   // 0x0000000140BC1560
    ~String_0000000140BC1560()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct View_141101030
{
    const char* pData;                              // 0x00
    unsigned long long nSize;                       // 0x08
    __forceinline View_141101030(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
// The empty text.
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Text_141101030
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;                   // 0x10
    char aBuffer[16];                               // 0x18

    __forceinline Text_141101030(const char* szText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, szText, nLength); }
    __forceinline Text_141101030(View_141101030 t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
    __forceinline ~Text_141101030()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct Context_140145EC0
{
    void* pUser;
};
struct sub_00000001407B6C00_Client
{
    char aUnknown00[0x80];
    Context_140145EC0* (*pfnContextInit)(void* pContextData);   // 0x80
};
extern sub_00000001407B6C00_Client* g_0000000141F40E20;   // 0x0000000141F40E20
extern char g_000000014198BDE8[];   // 0x000000014198BDE8
extern Context_140145EC0 g_000000014198BDF8;   // 0x000000014198BDF8

// The Steam client's context, or an empty one without the client.
static __forceinline Context_140145EC0* GetContext()
{
    if (g_0000000141F40E20)
    {
        Context_140145EC0* (*pfnContextInit)(void* pContextData) = g_0000000141F40E20->pfnContextInit;
        return pfnContextInit(g_000000014198BDE8);
    }
    return &g_000000014198BDF8;
}

int sub_0000000141133390(const String_0000000140BC1560& tKey, const Text_141101030& tName, const Text_141101030& tValue, unsigned long long nValueSize, int nRoot, int nType);   // 0x0000000141133390

struct Launcher_141101030
{
    const char* szProduct;                          // 0x00
};

// Writes an empty WEB_TOKEN value under the product's launch options and returns it. The last two arguments are constants in
// the original (link-time code generation folded them into 0x141133390 and dropped them); the values here only keep the order.
static __forceinline Text_141101030 WriteEmpty(Launcher_141101030* pLauncher)
{
    Text_141101030 tValue(g_00000001415F6C40, 0);
    sub_0000000141133390(String_0000000140BC1560("%s%s", "Software\\Blizzard Entertainment\\Battle.net\\Launch Options\\", pLauncher->szProduct), Text_141101030("WEB_TOKEN", 9), tValue, tValue.nSize, (int)tValue.nSize, (int)tValue.nSize);
    return tValue;
}

// Writes the empty token when no client gives one.
// 0x0000000141101030
void sub_0000000141101030(void* pUnused, Launcher_141101030* pLauncher)
{
    GetContext()->pUser == nullptr && (WriteEmpty(pLauncher), true);
}
