// Returns a function-local static type descriptor, built on first use: its type info and then its fields, two of
// which point back at this accessor. Written by contrib/families/typedesc.py.
struct StringView_1404D6980
{
    const char* szData;
    unsigned long long nLength;

    StringView_1404D6980() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1404D6980
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1404D6980 tName;     // 0x08

    TypeInfo_1404D6980(unsigned int nIndexIn, unsigned int nIdIn, StringView_1404D6980 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

int sub_00000001404D9B10();   // 0x00000001404D9B10

// The type's info: its index and id (both from the shared counter, taken once) and an empty name.
__forceinline TypeInfo_1404D6980 GetTypeInfo_1404D6980()
{
    const unsigned int nIndex = sub_00000001404D9B10();
    const unsigned int nId = sub_00000001404D9B10();
    return TypeInfo_1404D6980(nIndex, nId, StringView_1404D6980());
}
int sub_0000000140078600();   // 0x0000000140078600

struct Object_1404D6980;
Object_1404D6980* sub_00000001404D6980();

typedef int (*Callback_1404D6980)();
typedef Object_1404D6980* (*Accessor_1404D6980)();

struct Object_1404D6980
{
    TypeInfo_1404D6980 typeInfo;            // 0x00
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    unsigned long long n30;                 // 0x30
    unsigned long long n38;                 // 0x38
    int n40;                                // 0x40
    short n44;                              // 0x44
    unsigned long long n48;                 // 0x48
    Callback_1404D6980 pfn50;               // 0x50
    Accessor_1404D6980 pfn58;               // 0x58
    Accessor_1404D6980 pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

    __forceinline Object_1404D6980()
        : typeInfo(GetTypeInfo_1404D6980())
    {
        n18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0x1;
        n38 = 0x100;
        n40 = 0x0;
        n44 = 0;
        n48 = 0;
        pfn50 = sub_0000000140078600;
        pfn58 = sub_00000001404D6980;
        pfn60 = sub_00000001404D6980;
        n68 = 0;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        n90 = 0;
    }
};

// 0x00000001404D6980
Object_1404D6980* sub_00000001404D6980()
{
    static Object_1404D6980 s_object;
    return &s_object;
}
