extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0

struct Initializer_000000014012C910
{
    Initializer_000000014012C910()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs the string this copies into is this unit's own type

struct Registry_140600F10
{
    struct Group
    {
        char aUnk00[0x68];
        int nKey;                           // 0x68
        char aUnk6C[0x1C8 - 0x6C];
    };
    Group aGroups[1];
};
extern Registry_140600F10 g_0000000141E99E90;   // 0x0000000141E99E90
// iblis: differs the registry of input bindings, by its layout
extern int g_PlayerIndex;   // 0x0000000141DD2314
int sub_0000000140136200(Registry_140600F10* pRegistry, int nKey);   // 0x0000000140136200
// iblis: differs the owner is the registry this unit lays out
int sub_0000000140135E60(Registry_140600F10* pRegistry, int nGroup, int nValue);   // 0x0000000140135E60
// iblis: differs the owner is the registry this unit lays out

struct StringView_140600F10
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A string with a 16-byte inline buffer; a negative capacity marks storage it does not own.
struct String_140600F10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140600F10(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(this, pText, nLength);
    }
    ~String_140600F10()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Request_140600F10
{
    struct Ids { int nId; int nBaseId; } tIds = {};  // 0x00
    int nKind = 0;                          // 0x08
    String_140600F10 sName;                 // 0x10
    void* p38 = nullptr;                    // 0x38

    Request_140600F10(int nValue, bool bBase, const StringView_140600F10& tName);
};

// A request for the value's id; with bBase, for the base value of the group as well.
// 0x0000000140600F10
Request_140600F10::Request_140600F10(int nValue, bool bBase, const StringView_140600F10& tName)
    : sName(tName.pData, tName.nSize)
{
    static Initializer_000000014012C910 s_tInit;
    const unsigned int nGroup = g_PlayerIndex;
    const int nFound = sub_0000000140135E60(&g_0000000141E99E90, nGroup, nValue);
    if (bBase)
    {
        tIds.nId = sub_0000000140136200(&g_0000000141E99E90, g_0000000141E99E90.aGroups[nGroup].nKey);
        tIds.nBaseId = nFound;
        nKind = 2;
    }
    else
    {
        tIds.nId = nFound;
        nKind = 1;
    }
}
