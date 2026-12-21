// Returns a function-local static type descriptor, built on first use: its type info and then its fields, two of
// which point back at this accessor. Written by contrib/families/typedesc.py.
struct StringView_140578D40
{
    const char* szData;
    unsigned long long nLength;

    StringView_140578D40() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_140578D40
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140578D40 tName;     // 0x08

    TypeInfo_140578D40(unsigned int nIndexIn, unsigned int nIdIn, StringView_140578D40 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

int sub_0000000140599F10();   // 0x0000000140599F10

// The type's info: its index and id (both from the shared counter, taken once) and an empty name.
__forceinline TypeInfo_140578D40 GetTypeInfo_140578D40()
{
    const unsigned int nIndex = sub_0000000140599F10();
    const unsigned int nId = sub_0000000140599F10();
    return TypeInfo_140578D40(nIndex, nId, StringView_140578D40());
}
int sub_0000000140087430();   // 0x0000000140087430

struct Object_140578D40;
Object_140578D40* sub_0000000140578D40();   // 0x0000000140578D40

typedef int (*Callback_140578D40)();
typedef Object_140578D40* (*Accessor_140578D40)();

struct Object_140578D40
{
    TypeInfo_140578D40 typeInfo;            // 0x00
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
    Callback_140578D40 pfn50;               // 0x50
    Accessor_140578D40 pfn58;               // 0x58
    Accessor_140578D40 pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

    __forceinline Object_140578D40()
        : typeInfo(GetTypeInfo_140578D40())
    {
        n18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0x68;
        n38 = 0;
        n3C = 0x10000;
        n40 = 0x0;
        n44 = 0;
        n48 = 0;
        pfn50 = sub_0000000140087430;
        pfn58 = sub_0000000140578D40;
        pfn60 = sub_0000000140578D40;
        n68 = 0;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        n90 = 0;
    }
};

struct TypeList_140552310
{
    Object_140578D40* pHead;                // 0x00
};

extern TypeList_140552310 g_0000000141F6D1D0;   // 0x0000000141F6D1D0

struct TypeListRef_140552310
{
    TypeList_140552310* pList;
    TypeListRef_140552310(TypeList_140552310* p) : pList(p) {}
};

__forceinline TypeList_140552310* GetTypeList_140552310()
{
    static TypeListRef_140552310 s_tRef(&g_0000000141F6D1D0);
    return s_tRef.pList;
}

struct FieldHandle_140552310
{
    void** ppField;
};

struct Registrar_140552310
{
    FieldHandle_140552310 Register(int nValue);
};

// Pushes the type descriptor onto the global type list with the given value and returns a handle to its +0x28 field.
// 0x0000000140552310
FieldHandle_140552310 Registrar_140552310::Register(int nValue)
{
    Object_140578D40* pDesc = sub_0000000140578D40();
    pDesc->n18 = nValue;
    pDesc->p20 = GetTypeList_140552310()->pHead;
    GetTypeList_140552310()->pHead = pDesc;
    FieldHandle_140552310 tHandle;
    tHandle.ppField = &pDesc->p28;
    return tHandle;
}
