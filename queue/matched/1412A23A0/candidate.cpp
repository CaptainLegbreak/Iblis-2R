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

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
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
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

struct String_1412A23A0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    __forceinline String_1412A23A0()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    __forceinline ~String_1412A23A0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

struct StringView_1412A23A0
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
};

struct Session_1412A23A0
{
    char pad000[0xAC];
    int nStartTime;                 // 0xAC
    int nState;                     // 0xB0
    char pad0B4[0x1A0 - 0xB4];
    String_1412A23A0 tName;         // 0x1A0
};

struct Owner_1412A23A0
{
    void* pVtbl;                    // 0x00
    Session_1412A23A0* pSession;    // 0x08
};

// Stores the new name on the session, resets its state and stamps it with the current time in
// whole seconds since 1970.
// 0x00000001412A23A0
void sub_00000001412A23A0(Owner_1412A23A0* pOwner, const StringView_1412A23A0* pName)
{
    String_1412A23A0 tName;
    ((String_1400357E0*)(&tName))->assign(pName->pData, pName->nSize);
    ((String_1400357E0*)(&pOwner->pSession->tName))->assign(tName.pData, tName.nSize);
    pOwner->pSession->nState = -1;
    D2FileTimeStrc ft;
    g_0000000141C2D868(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    long long nanos = (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    pOwner->pSession->nStartTime = (int)(nanos / 1000000000ll);
}
