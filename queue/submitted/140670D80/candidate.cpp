
// Non-original: an argument passed as a class of one member; only the order of the register loads depends on it.
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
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

struct Registry_140670D80
{
    struct Group
    {
        char aUnk00[0x68];
        int nKey;                           // 0x68
        char aUnk6C[0x1C8 - 0x6C];
    };
    Group aGroups[1];
};
extern Registry_140670D80 g_0000000141F892A0;   // 0x0000000141F892A0
// iblis: differs the registry of input bindings, by its layout
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
int sub_0000000140162490(Registry_140670D80* pRegistry, int nKey);   // 0x0000000140162490
// iblis: differs the owner is the registry this unit lays out
int sub_00000001401620A0(Registry_140670D80* pRegistry, int nGroup, Par_E<int> nValue);   // 0x00000001401620A0
// iblis: differs the owner is the registry this unit lays out

struct StringView_140670D80
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A string with a 16-byte inline buffer; a negative capacity marks storage it does not own.
struct String_140670D80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140670D80(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, pText, nLength);
    }
    ~String_140670D80()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Request_140670D80
{
    struct Ids { int nId; int nBaseId; } tIds = {};  // 0x00
    int nKind = 0;                          // 0x08
    String_140670D80 sName;                 // 0x10
    void* p38 = nullptr;                    // 0x38

    __forceinline Request_140670D80(int nValue, bool bBase, const StringView_140670D80& tName)
        : sName(tName.pData, tName.nSize)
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

struct Handler_140670D80;
void sub_0000000140670EA0(Handler_140670D80* pThis, Request_140670D80* pRequest);   // 0x0000000140670EA0
// iblis: differs the same object, seen through the types this unit names

// Sends the request for the value, named by the view.
// 0x0000000140670D80
void sub_0000000140670D80(Handler_140670D80* pThis, int nValue, const StringView_140670D80* pName)
{
    Request_140670D80 tRequest(nValue, true, *pName);
    sub_0000000140670EA0(pThis, &tRequest);
}
