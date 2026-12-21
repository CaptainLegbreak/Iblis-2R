// Returns a function-local static type descriptor, built on first use: its type info and then its fields, two of
// which point back at this accessor. Written by contrib/families/typedesc.py.
struct StringView_1408891E0
{
    const char* szData;
    unsigned long long nLength;

    StringView_1408891E0() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1408891E0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408891E0 tName;     // 0x08

    TypeInfo_1408891E0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408891E0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

int sub_00000001405B9E70();   // 0x00000001405B9E70

// The type's info: its index and id (both from the shared counter, taken once) and an empty name.
__forceinline TypeInfo_1408891E0 GetTypeInfo_1408891E0()
{
    const unsigned int nIndex = sub_00000001405B9E70();
    const unsigned int nId = sub_00000001405B9E70();
    return TypeInfo_1408891E0(nIndex, nId, StringView_1408891E0());
}
int sub_0000000140087430();   // 0x0000000140087430

struct Object_1408891E0;
Object_1408891E0* sub_00000001408891E0();   // 0x00000001408891E0

typedef int (*Callback_1408891E0)();
typedef Object_1408891E0* (*Accessor_1408891E0)();

struct Object_1408891E0
{
    TypeInfo_1408891E0 typeInfo;            // 0x00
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
    Callback_1408891E0 pfn50;               // 0x50
    Accessor_1408891E0 pfn58;               // 0x58
    Accessor_1408891E0 pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

};

struct Object_1405452E0;
Object_1405452E0* sub_00000001405452E0();   // 0x00000001405452E0
struct MetaHandle_1408A4BD0;
struct MetaAny_140548580;
bool sub_00000001408A4BD0(MetaHandle_1408A4BD0* pInstance, MetaAny_140548580* pValue);   // 0x00000001408A4BD0
// iblis: differs only its address is taken here; the verified prototype takes both by value
void sub_00000001408A4D10();   // 0x00000001408A4D10

struct MetaNode_14086C9B0
{
    int nId;                                // 0x00
    Object_1408891E0* pType;                // 0x08
    MetaNode_14086C9B0* pNext;              // 0x10
    void* p18;                              // 0x18
    bool b20;                               // 0x20
    Object_1405452E0* (*pfnType)();         // 0x28
    bool (*pfnSet)(MetaHandle_1408A4BD0*, MetaAny_140548580*);   // 0x30
    void (*pfnGet)();                       // 0x38
};

struct FieldHandle_14086C9B0
{
    void** ppField;
};
struct Registrar_14086C9B0
{
    FieldHandle_14086C9B0 Register(int nId);
};

// Links the type's data node (built once) onto the type's data list under the given id; returns a handle to it.
// 0x000000014086C9B0
FieldHandle_14086C9B0 Registrar_14086C9B0::Register(int nId)
{
    Object_1408891E0* pType = sub_00000001408891E0();
    static MetaNode_14086C9B0 s_tNode = { 0, pType, nullptr, nullptr, false, sub_00000001405452E0, sub_00000001408A4BD0, sub_00000001408A4D10 };
    s_tNode.nId = nId;
    s_tNode.pNext = (MetaNode_14086C9B0*)pType->p80;
    pType->p80 = &s_tNode;
    FieldHandle_14086C9B0 tHandle;
    tHandle.ppField = &s_tNode.p18;
    return tHandle;
}
