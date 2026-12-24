// Returns a function-local static type descriptor, built on first use: its type info and then its fields, two of
// which point back at this accessor. Written by contrib/families/typedesc.py.
struct StringView_1405BAA80
{
    const char* szData;
    unsigned long long nLength;

    StringView_1405BAA80() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1405BAA80
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405BAA80 tName;     // 0x08

    TypeInfo_1405BAA80(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405BAA80 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

int sub_00000001405AF740();   // 0x00000001405AF740

// The type's info: its index and id (both from the shared counter, taken once) and an empty name.
__forceinline TypeInfo_1405BAA80 GetTypeInfo_1405BAA80()
{
    const unsigned int nIndex = sub_00000001405AF740();
    const unsigned int nId = sub_00000001405AF740();
    return TypeInfo_1405BAA80(nIndex, nId, StringView_1405BAA80());
}
int sub_0000000140078600();   // 0x0000000140078600

struct Object_1405BAA80;
Object_1405BAA80* sub_00000001405BAA80();

typedef int (*Callback_1405BAA80)();
typedef Object_1405BAA80* (*Accessor_1405BAA80)();

struct Object_1405BAA80
{
    TypeInfo_1405BAA80 typeInfo;            // 0x00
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
    Callback_1405BAA80 pfn50;               // 0x50
    Accessor_1405BAA80 pfn58;               // 0x58
    Accessor_1405BAA80 pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

    __forceinline Object_1405BAA80()
        : typeInfo(GetTypeInfo_1405BAA80())
    {
        n18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0x9b;
        n38 = 0;
        n3C = 0x10000;
        n40 = 0x0;
        n44 = 0;
        n48 = 0;
        pfn50 = sub_0000000140078600;
        pfn58 = sub_00000001405BAA80;
        pfn60 = sub_00000001405BAA80;
        n68 = 0;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        n90 = 0;
    }
};

// 0x00000001405BAA80
Object_1405BAA80* sub_00000001405BAA80()
{
    static Object_1405BAA80 s_object;
    return &s_object;
}
