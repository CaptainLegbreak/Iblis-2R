// Returns a function-local static type descriptor, built on first use: its type info and then its fields, two of
// which point back at this accessor. Written by contrib/families/typedesc.py.
struct StringView_140629B70
{
    const char* szData;
    unsigned long long nLength;

    StringView_140629B70() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_140629B70
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140629B70 tName;     // 0x08

    TypeInfo_140629B70(unsigned int nIndexIn, unsigned int nIdIn, StringView_140629B70 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

int sub_0000000140638430();   // 0x0000000140638430

// The type's info: its index and id (both from the shared counter, taken once) and an empty name.
__forceinline TypeInfo_140629B70 GetTypeInfo_140629B70()
{
    const unsigned int nIndex = sub_0000000140638430();
    const unsigned int nId = sub_0000000140638430();
    return TypeInfo_140629B70(nIndex, nId, StringView_140629B70());
}
int sub_0000000140087430();   // 0x0000000140087430

struct Object_140629B70;
Object_140629B70* sub_0000000140629B70();

typedef int (*Callback_140629B70)();
typedef Object_140629B70* (*Accessor_140629B70)();

struct Object_140629B70
{
    TypeInfo_140629B70 typeInfo;            // 0x00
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
    Callback_140629B70 pfn50;               // 0x50
    Accessor_140629B70 pfn58;               // 0x58
    Accessor_140629B70 pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

    __forceinline Object_140629B70()
        : typeInfo(GetTypeInfo_140629B70())
    {
        n18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0x60;
        n38 = 0;
        n3C = 0x10000;
        n40 = 0x0;
        n44 = 0;
        n48 = 0;
        pfn50 = sub_0000000140087430;
        pfn58 = sub_0000000140629B70;
        pfn60 = sub_0000000140629B70;
        n68 = 0;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        n90 = 0;
    }
};

// 0x0000000140629B70
Object_140629B70* sub_0000000140629B70()
{
    static Object_140629B70 s_object;
    return &s_object;
}
