// Returns a function-local static type descriptor, built on first use: its type info (0x1405C93B0) and then its
// fields, two of which point back at this accessor.
struct StringView_1405C93B0
{
    const char* szData;
    unsigned long long nLength;

    StringView_1405C93B0() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1405C93B0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405C93B0 tName;     // 0x08

    TypeInfo_1405C93B0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405C93B0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

TypeInfo_1405C93B0 sub_00000001405C93B0();   // 0x00000001405C93B0
int sub_0000000140087430();   // 0x0000000140087430

struct Object_14082D3B0;
Object_14082D3B0* sub_000000014082D3B0();

typedef int (*Callback_14082D3B0)();

typedef Object_14082D3B0* (*Accessor_14082D3B0)();

struct Object_14082D3B0
{
    TypeInfo_1405C93B0 typeInfo;            // 0x00
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    unsigned long long n30;                 // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    short n44;                              // 0x44
    unsigned long long n48;                 // 0x48
    Callback_14082D3B0 pfn50;               // 0x50
    Accessor_14082D3B0 pfn58;               // 0x58
    Accessor_14082D3B0 pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

    __forceinline Object_14082D3B0()
        : typeInfo(sub_00000001405C93B0())
    {
        n18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 2;
        n38 = 0;
        n3C = 0x10000;
        n40 = 0;
        n44 = 0;
        n48 = 0;
        pfn50 = sub_0000000140087430;
        pfn58 = sub_000000014082D3B0;
        pfn60 = sub_000000014082D3B0;
        n68 = 0;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        n90 = 0;
    }
};

// 0x000000014082D3B0
Object_14082D3B0* sub_000000014082D3B0()
{
    static Object_14082D3B0 s_object;
    return &s_object;
}
