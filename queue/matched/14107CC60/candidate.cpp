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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_0000000140B47220
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    long long nCapacity;                            // 0x10
    char aBuffer[0x10];                             // 0x18
    String_0000000140B47220(const char* szFormat, ...);   // 0x0000000140B47220
    ~String_0000000140B47220()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct View_14107CC60
{
    const char* pData;                              // 0x00
    unsigned long long nSize;                       // 0x08
    __forceinline View_14107CC60(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
// The empty text.

struct Text_14107CC60
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;                   // 0x10
    char aBuffer[16];                               // 0x18

    __forceinline Text_14107CC60(const char* szText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, szText, nLength); }
    __forceinline Text_14107CC60(View_14107CC60 t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    __forceinline ~Text_14107CC60()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct Context_1401203D0
{
    void* pUser;
};
struct sub_0000000140746EF0_Client
{
    char aUnknown00[0x80];
    Context_1401203D0* (*pfnContextInit)(void* pContextData);   // 0x80
};
extern sub_0000000140746EF0_Client* g_0000000141E51BB0;   // 0x0000000141E51BB0
extern char g_000000014189CDE8[];   // 0x000000014189CDE8
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8

// The Steam client's context, or an empty one without the client.
static __forceinline Context_1401203D0* GetContext()
{
    if (g_0000000141E51BB0)
    {
        Context_1401203D0* (*pfnContextInit)(void* pContextData) = g_0000000141E51BB0->pfnContextInit;
        return pfnContextInit(g_000000014189CDE8);
    }
    return &g_000000014189CDF8;
}

int sub_00000001410AED50(const String_0000000140B47220& tKey, const Text_14107CC60& tName, const Text_14107CC60& tValue, unsigned long long nValueSize, int nRoot, int nType);   // 0x00000001410AED50

struct Launcher_14107CC60
{
    const char* szProduct;                          // 0x00
};

// Writes an empty WEB_TOKEN value under the product's launch options and returns it. The last two arguments are constants in
// the original (link-time code generation folded them into 0x1410AED50 and dropped them); the values here only keep the order.
static __forceinline Text_14107CC60 WriteEmpty(Launcher_14107CC60* pLauncher)
{
    Text_14107CC60 tValue("", 0);
    sub_00000001410AED50(String_0000000140B47220("%s%s", "Software\\Blizzard Entertainment\\Battle.net\\Launch Options\\", pLauncher->szProduct), Text_14107CC60("WEB_TOKEN", 9), tValue, tValue.nSize, (int)tValue.nSize, (int)tValue.nSize);
    return tValue;
}

// Writes the empty token when no client gives one.
// 0x000000014107CC60
void sub_000000014107CC60(void* pUnused, Launcher_14107CC60* pLauncher)
{
    GetContext()->pUser == nullptr && (WriteEmpty(pLauncher), true);
}
