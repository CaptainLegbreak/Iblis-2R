// A type descriptor built on first use: two ids from the shared counter, the object size and getters that return it.
int sub_000000014059B8F0();   // 0x000000014059B8F0
int sub_0000000140087430();   // 0x0000000140087430

struct Span_140578B20
{
    void* pData;
    unsigned long long nSize;
    Span_140578B20() : pData(nullptr), nSize(0) {}
};

struct __declspec(align(16)) Pair_140578B20
{
    void* pFirst;
    void* pSecond;
};

struct TypeInfo_140578B20;
typedef TypeInfo_140578B20* (*Getter_140578B20)();

struct __declspec(align(16)) TypeInfo_140578B20
{
    int nId;                                // 0x00
    int nBaseId;                            // 0x04
    Span_140578B20 tName;                   // 0x08
    int n18;                                // 0x18
    Pair_140578B20 a20;                     // 0x20
    unsigned long long nSize;               // 0x30
    int n38;                                // 0x38
    bool b3C;                               // 0x3C
    bool b3D;                               // 0x3D
    bool b3E;                               // 0x3E
    bool b3F;                               // 0x3F
    int n40;                                // 0x40
    short n44;                              // 0x44
    void* p48;                              // 0x48
    int (*pfnDefault)();                    // 0x50
    Getter_140578B20 pfnGet;                // 0x58
    Getter_140578B20 pfnGetBase;            // 0x60
    void* p68;                              // 0x68
    Pair_140578B20 a70;                     // 0x70
    Pair_140578B20 a80;                     // 0x80
    void* p90;                              // 0x90

    TypeInfo_140578B20(int nNewBaseId, int nNewId, unsigned long long nNewSize, int (*pfnNewDefault)(), Getter_140578B20 pfnNewGet, Span_140578B20 tNewName)
        : nId(nNewId), nBaseId(nNewBaseId), tName(tNewName), n18(0), a20(), nSize(nNewSize), n38(0),
          b3C(false), b3D(false), b3E(true), b3F(false), n40(0), n44(0), p48(nullptr),
          pfnDefault(pfnNewDefault), pfnGet(pfnNewGet), pfnGetBase(pfnNewGet), p68(nullptr), a70(), a80(), p90(nullptr)
    {
    }
};

// 0x0000000140578B20
TypeInfo_140578B20* sub_0000000140578B20()
{
    static TypeInfo_140578B20 s_tInfo(sub_000000014059B8F0(), sub_000000014059B8F0(), 0x10, sub_0000000140087430, sub_0000000140578B20, Span_140578B20());
    return &s_tInfo;
}
