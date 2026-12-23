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

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct D2FileTimeStrc
{
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};
union ULARGE_INTEGER
{
    struct
    {
        unsigned long LowPart;
        unsigned long HighPart;
    };
    unsigned long long QuadPart;
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

struct String_141328950
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    __forceinline String_141328950()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    __forceinline ~String_141328950()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

struct StringView_141328950
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
};

struct Session_141328950
{
    char pad000[0xAC];
    int nStartTime;                 // 0xAC
    int nState;                     // 0xB0
    char pad0B4[0x1A0 - 0xB4];
    String_141328950 tName;         // 0x1A0
};

struct Owner_141328950
{
    void* pVtbl;                    // 0x00
    Session_141328950* pSession;    // 0x08
};

// Stores the new name on the session, resets its state and stamps it with the current time in
// whole seconds since 1970.
// 0x0000000141328950
void sub_0000000141328950(Owner_141328950* pOwner, const StringView_141328950* pName)
{
    String_141328950 tName;
    ((String_140035890*)(&tName))->assign(pName->pData, pName->nSize);
    ((String_140035890*)(&pOwner->pSession->tName))->assign(tName.pData, tName.nSize);
    pOwner->pSession->nState = -1;
    D2FileTimeStrc ft;
    g_0000000141D1CA40(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    long long nanos = (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    pOwner->pSession->nStartTime = (int)(nanos / 1000000000ll);
}
