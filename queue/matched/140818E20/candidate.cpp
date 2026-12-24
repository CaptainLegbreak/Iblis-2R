// Returns a function-local static type descriptor, built on first use: its type info (0x14055A3B0) and then its
// fields, two of which point back at this accessor.
struct StringView_14055A3B0
{
    const char* szData;
    unsigned long long nLength;

    StringView_14055A3B0() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_14055A3B0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14055A3B0 tName;     // 0x08

    TypeInfo_14055A3B0(unsigned int nIndexIn, unsigned int nIdIn, StringView_14055A3B0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

TypeInfo_14055A3B0 sub_000000014055A3B0();   // 0x000000014055A3B0
int sub_0000000140078600();   // 0x0000000140078600

struct Object_140818E20;
Object_140818E20* sub_0000000140818E20();

typedef int (*Callback_140818E20)();

typedef Object_140818E20* (*Accessor_140818E20)();

struct Object_140818E20
{
    TypeInfo_14055A3B0 typeInfo;            // 0x00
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
    Callback_140818E20 pfn50;               // 0x50
    Accessor_140818E20 pfn58;               // 0x58
    Accessor_140818E20 pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

    __forceinline Object_140818E20()
        : typeInfo(sub_000000014055A3B0())
    {
        n18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 1;
        n38 = 0;
        n3C = 0x10000;
        n40 = 0;
        n44 = 0;
        n48 = 0;
        pfn50 = sub_0000000140078600;
        pfn58 = sub_0000000140818E20;
        pfn60 = sub_0000000140818E20;
        n68 = 0;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        n90 = 0;
    }
};

// 0x0000000140818E20
Object_140818E20* sub_0000000140818E20()
{
    static Object_140818E20 s_object;
    return &s_object;
}
