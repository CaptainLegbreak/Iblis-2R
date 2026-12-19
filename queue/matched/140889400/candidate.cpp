// Returns a function-local static type descriptor, built on first use: its type info (0x1408B4D50) and then its
// fields, two of which point back at this accessor.
struct StringView_1408B4D50
{
    const char* szData;
    unsigned long long nLength;

    StringView_1408B4D50() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1408B4D50
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408B4D50 tName;     // 0x08

    TypeInfo_1408B4D50(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408B4D50 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

TypeInfo_1408B4D50 sub_00000001408B4D50();   // 0x00000001408B4D50
int sub_0000000140087430();   // 0x0000000140087430

struct Object_140889400;
Object_140889400* sub_0000000140889400();

typedef int (*Callback_140889400)();

typedef Object_140889400* (*Accessor_140889400)();

struct Object_140889400
{
    TypeInfo_1408B4D50 typeInfo;            // 0x00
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
    Callback_140889400 pfn50;               // 0x50
    Accessor_140889400 pfn58;               // 0x58
    Accessor_140889400 pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

    __forceinline Object_140889400()
        : typeInfo(sub_00000001408B4D50())
    {
        n18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0x24;
        n38 = 0;
        n3C = 0x10000;
        n40 = 0;
        n44 = 0;
        n48 = 0;
        pfn50 = sub_0000000140087430;
        pfn58 = sub_0000000140889400;
        pfn60 = sub_0000000140889400;
        n68 = 0;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        n90 = 0;
    }
};

// 0x0000000140889400
Object_140889400* sub_0000000140889400()
{
    static Object_140889400 s_object;
    return &s_object;
}
