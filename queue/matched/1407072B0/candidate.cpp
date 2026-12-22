// 0x00000001407072B0  reads the state machine component from the data file: its fields through EnTT meta, then the file name
// iblis: std:c++17
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

struct JsonMember;
struct JsonValue
{
    union
    {
        char szShort[14];
        struct { unsigned int nLength; unsigned int nHash; unsigned long long nText; } s;
        struct { char a[14]; unsigned short nFlags; } f;
    };
    bool IsNull() const { return f.nFlags == 0; }
    bool IsString() const { return (f.nFlags >> 10) & 1; }
    const char* GetString() const { return (f.nFlags & 0x1000) ? szShort : (const char*)(s.nText & 0xFFFFFFFFFFFFull); }
};
struct JsonMember
{
    JsonValue name;     // 0x00
    JsonValue value;    // 0x10
};
struct MemberIterator_140069470
{
    JsonMember* pMember;

    MemberIterator_140069470() {}
    MemberIterator_140069470(const MemberIterator_140069470& o) : pMember(o.pMember) {}
    explicit MemberIterator_140069470(JsonMember* p) : pMember(p) {}
    bool operator==(const MemberIterator_140069470& tOther) const { return pMember == tOther.pMember; }
    JsonMember* operator->() const { return pMember; }
};
struct JsonObject
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08 (low 48 bits)

    JsonMember* GetMembers() const { return (JsonMember*)(nMembers & 0xFFFFFFFFFFFFull); }
    MemberIterator_140069470 MemberEnd() { return MemberIterator_140069470(GetMembers() + nSize); }
};

struct Registry_140706BE0;

struct NameView_1407072B0
{
    const char* pText;
    unsigned long long nLength;

    __forceinline void Set() { pText = nullptr; nLength = 0; }
    __forceinline void Set(const char* p) { unsigned long long n = *p == 0 ? 0 : strlen(p); pText = p; nLength = n; }
    __forceinline NameView_1407072B0() : pText(nullptr), nLength(0) {}
    __forceinline NameView_1407072B0(const char* p) : pText(p), nLength(*p == 0 ? 0 : strlen(p)) {}
};
struct Component_140706BE0
{
    char pad00[0x10];
    NameView_1407072B0 tFileName;   // 0x10
};

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_1406EF1C0;
struct Descriptor_1406E7310
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1406EF1C0
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_1406EF1C0)(int nOp, const MetaAny_1406EF1C0* pAny, void* pOther);
struct Storage_1407091B0;
void* sub_00000001407091B0(int nOp, Storage_1407091B0* pStorage, void* pOther);   // 0x00000001407091B0
struct Object_1406E7640;
Object_1406E7640* sub_00000001406E7640();   // 0x00000001406E7640

template <class T>
inline void Swap_1406EF1C0(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_1406EF1C0
{
    AnyVtable_1406EF1C0 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_1406EF1C0()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_1406EF1C0)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_1406EF1C0(Component_140706BE0* pReference)
        : pfnVtable((AnyVtable_1406EF1C0)&sub_00000001407091B0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1406EF1C0 : BasicAny_1406EF1C0
{
    void (*pVtable)();              // 0x18
    Descriptor_1406E7310* pNode;      // 0x20

    __forceinline MetaAny_1406EF1C0() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_1406EF1C0(Component_140706BE0* pReference)
        : BasicAny_1406EF1C0(pReference), pVtable(&sub_000000014005F410), pNode(reinterpret_cast<Descriptor_1406E7310*>(sub_00000001406E7640()))
    {
    }
    __forceinline MetaAny_1406EF1C0(MetaAny_1406EF1C0&& other) : MetaAny_1406EF1C0()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_1406EF1C0(pVtable, other.pVtable);
        Swap_1406EF1C0(pNode, other.pNode);
    }
    __forceinline MetaAny_1406EF1C0& operator=(MetaAny_1406EF1C0&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_1406EF1C0(other.pVtable, pVtable);
        Swap_1406EF1C0(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_1406EF1C0()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF1C0
{
    MetaAny_1406EF1C0 tAny;

    __forceinline explicit MetaHandle_1406EF1C0(Component_140706BE0& tReference) { tAny = MetaAny_1406EF1C0(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; };
struct Value_1406EF1C0
{
    JsonObject* pValue;
    __forceinline Value_1406EF1C0(JsonObject* p) : pValue(p) {}
    __forceinline Value_1406EF1C0(const Value_1406EF1C0& o) : pValue(o.pValue) {}
};
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560
// iblis: differs declared as in the other component readers (0x00000001406EF1C0), over their own meta_handle

struct Registry_140706BE0;
Component_140706BE0* sub_0000000140706BE0(Registry_140706BE0* pRegistry, unsigned int nEntity);   // 0x0000000140706BE0

__forceinline Component_140706BE0& ReadComponent(Registry_140706BE0* pRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, Value_1406EF1C0 tValue)
{
    Component_140706BE0& tComponent = *sub_0000000140706BE0(pRegistry, nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0(tValue));
    return tComponent;
}

JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140069470
__forceinline MemberIterator_140069470 MemberEnd(JsonObject* pObject) { return MemberIterator_140069470(pObject->GetMembers() + pObject->nSize); }

__forceinline MemberIterator_140069470 Find(JsonObject* pObject, const char* szName)
{
    JsonMember* pSlot;
    return MemberIterator_140069470(*FindMember(pObject, &pSlot, szName));
}
// 0x00000001407072B0
void sub_00000001407072B0(Registry_140706BE0* pRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_140706BE0& tComponent = ReadComponent(pRegistry, nEntity, tReader, tValue);
    MemberIterator_140069470 tFound = Find(tValue.pValue, "state_machine_filename");
    if (!(tFound == MemberEnd(tValue.pValue)) && !tFound->value.IsNull())
    {
        MemberIterator_140069470 tName = Find(tValue.pValue, "state_machine_filename");
        if (!(tName == MemberEnd(tValue.pValue)) && tName->value.IsString())
            tComponent.tFileName.Set(tName->value.GetString());
        else
            tComponent.tFileName.Set();
    }
}
