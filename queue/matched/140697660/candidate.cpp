// 0x0000000140697660  reads the state machine component from the data file: its fields through EnTT meta, then the file name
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
struct MemberIterator_140066420
{
    JsonMember* pMember;

    MemberIterator_140066420() {}
    MemberIterator_140066420(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    explicit MemberIterator_140066420(JsonMember* p) : pMember(p) {}
    bool operator==(const MemberIterator_140066420& tOther) const { return pMember == tOther.pMember; }
    JsonMember* operator->() const { return pMember; }
};
struct JsonObject
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08 (low 48 bits)

    JsonMember* GetMembers() const { return (JsonMember*)(nMembers & 0xFFFFFFFFFFFFull); }
    MemberIterator_140066420 MemberEnd() { return MemberIterator_140066420(GetMembers() + nSize); }
};

struct Registry_140696F90;

struct NameView_140697660
{
    const char* pText;
    unsigned long long nLength;

    __forceinline void Set() { pText = nullptr; nLength = 0; }
    __forceinline void Set(const char* p) { unsigned long long n = *p == 0 ? 0 : strlen(p); pText = p; nLength = n; }
    __forceinline NameView_140697660() : pText(nullptr), nLength(0) {}
    __forceinline NameView_140697660(const char* p) : pText(p), nLength(*p == 0 ? 0 : strlen(p)) {}
};
struct Component_140696F90
{
    char pad00[0x10];
    NameView_140697660 tFileName;   // 0x10
};

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_14067F590;
struct Descriptor_1406776E0
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_14067F590
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_14067F590)(int nOp, const MetaAny_14067F590* pAny, void* pOther);
struct Storage_140699560;
void* sub_0000000140699560(int nOp, Storage_140699560* pStorage, void* pOther);   // 0x0000000140699560
struct Object_140677A10;
Object_140677A10* sub_0000000140677A10();   // 0x0000000140677A10

template <class T>
inline void Swap_14067F590(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14067F590
{
    AnyVtable_14067F590 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_14067F590()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_14067F590)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_14067F590(Component_140696F90* pReference)
        : pfnVtable((AnyVtable_14067F590)&sub_0000000140699560), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14067F590 : BasicAny_14067F590
{
    void (*pVtable)();              // 0x18
    Descriptor_1406776E0* pNode;      // 0x20

    __forceinline MetaAny_14067F590() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_14067F590(Component_140696F90* pReference)
        : BasicAny_14067F590(pReference), pVtable(&sub_0000000140063C80), pNode(reinterpret_cast<Descriptor_1406776E0*>(sub_0000000140677A10()))
    {
    }
    __forceinline MetaAny_14067F590(MetaAny_14067F590&& other) : MetaAny_14067F590()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_14067F590(pVtable, other.pVtable);
        Swap_14067F590(pNode, other.pNode);
    }
    __forceinline MetaAny_14067F590& operator=(MetaAny_14067F590&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_14067F590(other.pVtable, pVtable);
        Swap_14067F590(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_14067F590()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067F590
{
    MetaAny_14067F590 tAny;

    __forceinline explicit MetaHandle_14067F590(Component_140696F90& tReference) { tAny = MetaAny_14067F590(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; };
struct Value_14067F590
{
    JsonObject* pValue;
    __forceinline Value_14067F590(JsonObject* p) : pValue(p) {}
    __forceinline Value_14067F590(const Value_14067F590& o) : pValue(o.pValue) {}
};
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930
// iblis: differs declared as in the other component readers (0x000000014067F590), over their own meta_handle

struct Registry_140696F90;
Component_140696F90* sub_0000000140696F90(Registry_140696F90* pRegistry, unsigned int nEntity);   // 0x0000000140696F90

__forceinline Component_140696F90& ReadComponent(Registry_140696F90* pRegistry, unsigned int nEntity, Reader_14067F590 tReader, Value_14067F590 tValue)
{
    Component_140696F90& tComponent = *sub_0000000140696F90(pRegistry, nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590(tValue));
    return tComponent;
}

JsonMember** FindMember(JsonObject* pObject, JsonMember** ppOut, const void* szName);   // 0x0000000140066420
__forceinline MemberIterator_140066420 MemberEnd(JsonObject* pObject) { return MemberIterator_140066420(pObject->GetMembers() + pObject->nSize); }

__forceinline MemberIterator_140066420 Find(JsonObject* pObject, const char* szName)
{
    JsonMember* pSlot;
    return MemberIterator_140066420(*FindMember(pObject, &pSlot, szName));
}
// 0x0000000140697660
void sub_0000000140697660(Registry_140696F90* pRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_140696F90& tComponent = ReadComponent(pRegistry, nEntity, tReader, tValue);
    MemberIterator_140066420 tFound = Find(tValue.pValue, "state_machine_filename");
    if (!(tFound == MemberEnd(tValue.pValue)) && !tFound->value.IsNull())
    {
        MemberIterator_140066420 tName = Find(tValue.pValue, "state_machine_filename");
        if (!(tName == MemberEnd(tValue.pValue)) && tName->value.IsString())
            tComponent.tFileName.Set(tName->value.GetString());
        else
            tComponent.tFileName.Set();
    }
}
