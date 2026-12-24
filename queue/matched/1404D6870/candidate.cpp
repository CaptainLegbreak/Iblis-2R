// Returns a function-local static type descriptor, built on first use: its type info and then its fields, two of
// which point back at this accessor. Written by contrib/families/typedesc.py.
struct StringView_1404D6870
{
    const char* szData;
    unsigned long long nLength;

    StringView_1404D6870() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1404D6870
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1404D6870 tName;     // 0x08

    TypeInfo_1404D6870(unsigned int nIndexIn, unsigned int nIdIn, StringView_1404D6870 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

int sub_00000001404D9B70();   // 0x00000001404D9B70

// The type's info: its index and id (both from the shared counter, taken once) and an empty name.
__forceinline TypeInfo_1404D6870 GetTypeInfo_1404D6870()
{
    const unsigned int nIndex = sub_00000001404D9B70();
    const unsigned int nId = sub_00000001404D9B70();
    return TypeInfo_1404D6870(nIndex, nId, StringView_1404D6870());
}
int sub_0000000140078600();   // 0x0000000140078600

struct Object_1404D6870;
Object_1404D6870* sub_00000001404D6870();

typedef int (*Callback_1404D6870)();
typedef Object_1404D6870* (*Accessor_1404D6870)();

struct Object_1404D6870
{
    TypeInfo_1404D6870 typeInfo;            // 0x00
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
    Callback_1404D6870 pfn50;               // 0x50
    Accessor_1404D6870 pfn58;               // 0x58
    Accessor_1404D6870 pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

    __forceinline Object_1404D6870()
        : typeInfo(GetTypeInfo_1404D6870())
    {
        n18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0x48;
        n38 = 0;
        n3C = 0x10000;
        n40 = 0x0;
        n44 = 0;
        n48 = 0;
        pfn50 = sub_0000000140078600;
        pfn58 = sub_00000001404D6870;
        pfn60 = sub_00000001404D6870;
        n68 = 0;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        n90 = 0;
    }
};

// 0x00000001404D6870
Object_1404D6870* sub_00000001404D6870()
{
    static Object_1404D6870 s_object;
    return &s_object;
}
