extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60

struct Initializer_0000000140157A00
{
    Initializer_0000000140157A00()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs the string this copies into is this unit's own type

struct Registry_1406710E0
{
    struct Group
    {
        char aUnk00[0x68];
        int nKey;                           // 0x68
        char aUnk6C[0x1C8 - 0x6C];
    };
    Group aGroups[1];
};
extern Registry_1406710E0 g_0000000141F892A0;   // 0x0000000141F892A0
// iblis: differs the registry of input bindings, by its layout
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
int sub_0000000140162490(Registry_1406710E0* pRegistry, int nKey);   // 0x0000000140162490
// iblis: differs the owner is the registry this unit lays out
int sub_00000001401620A0(Registry_1406710E0* pRegistry, int nGroup, int nValue);   // 0x00000001401620A0
// iblis: differs the owner is the registry this unit lays out

struct StringView_1406710E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A string with a 16-byte inline buffer; a negative capacity marks storage it does not own.
struct String_1406710E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_1406710E0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, pText, nLength);
    }
    ~String_1406710E0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Request_1406710E0
{
    struct Ids { int nId; int nBaseId; } tIds = {};  // 0x00
    int nKind = 0;                          // 0x08
    String_1406710E0 sName;                 // 0x10
    void* p38 = nullptr;                    // 0x38

    __forceinline Request_1406710E0(int nValue, bool bBase, const String_1406710E0& sText)
        : sName(sText.pData, sText.nSize)
    {
        static Initializer_0000000140157A00 s_tInit;
        const unsigned int nGroup = g_PlayerIndex;
        const int nFound = sub_00000001401620A0(&g_0000000141F892A0, nGroup, nValue);
        if (bBase)
        {
            tIds.nId = sub_0000000140162490(&g_0000000141F892A0, g_0000000141F892A0.aGroups[nGroup].nKey);
            tIds.nBaseId = nFound;
            nKind = 2;
        }
        else
        {
            tIds.nId = nFound;
            nKind = 1;
        }
    }
};

struct Handler_1406710E0;
void sub_0000000140671260(Handler_1406710E0* pThis, Request_1406710E0* pRequest);   // 0x0000000140671260

// Sends the request for the value, without a name.
// 0x00000001406710E0
void sub_00000001406710E0(Handler_1406710E0* pThis, int nValue)
{
    String_1406710E0 sName("", 0);
    Request_1406710E0 tRequest(nValue, true, sName);
    sub_0000000140671260(pThis, &tRequest);
}
