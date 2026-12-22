#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// EnTT meta: meta_getter<Type, &Type::member> for a bool member: a meta_any holding a copy of the member, or an empty one
// when the instance is not a Type. The handle is taken by value and destroyed here.
struct StringView_140890690
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140890690
{
    struct NoInit {};
    explicit TypeInfo_140890690(NoInit) {}
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140890690 tName;     // 0x08
    TypeInfo_140890690() : nIndex(0), nId(0), tName() {}
    TypeInfo_140890690(unsigned int nIndexIn, unsigned int nIdIn, StringView_140890690 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140890690& other) const { return nId == other.nId; }
};
extern int g_0000000141F6C978;   // 0x0000000141F6C978
int sub_00000001405D0BC0();   // 0x00000001405D0BC0

// type_seq<Type>: the type's index from the shared counter, taken on first use.
__forceinline unsigned int GetTypeIndex_140890690()
{
    static int s_nIndex = g_0000000141F6C978++;
    return s_nIndex;
}

// type_id<Type>(): its index, its id and an empty name.
__forceinline TypeInfo_140890690 GetTypeInfo_140890690()
{
    const unsigned int nIndex = GetTypeIndex_140890690();
    const unsigned int nId = sub_00000001405D0BC0();
    return TypeInfo_140890690(nIndex, nId, StringView_140890690{});
}

// The meta type node: its type info first, the destructor function at +0x90.
struct TypeNode_140890690
{
    TypeInfo_140890690 tInfo;       // 0x00
    char unk0x18[0x78];             // 0x18
    void (*pfnDtor)(void*);         // 0x90
};
struct Object_14088A1C0;
Object_14088A1C0* sub_000000014088A1C0();   // 0x000000014088A1C0
struct Object_140629D90;
Object_140629D90* sub_0000000140629D90();   // 0x0000000140629D90

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_140890690
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140890690
{
    ANY_OP_DTOR = 2,
    ANY_OP_REF = 4,
    ANY_OP_CGET = 5,
    ANY_OP_TYPE = 8,
};

struct BasicAny_140890690;
typedef const void* (*AnyVtable_140890690)(int nOp, const BasicAny_140890690* pAny, void* pOther);
int sub_0000000140087430();   // 0x0000000140087430
const void* sub_000000014063E3F0(int nOp, const BasicAny_140890690* pAny, void* pOther);   // 0x000000014063E3F0
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

template <class T>
inline void Swap_140890690(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_140890690
{
    AnyVtable_140890690 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10

    struct MoveTag {};
    __forceinline explicit BasicAny_140890690(MoveTag)
    {
        pfnVtable = (AnyVtable_140890690)&sub_0000000140087430;
        _ReadWriteBarrier();
        pStorage08 = nullptr;
    }
    __forceinline BasicAny_140890690()
    {
        pfnVtable = (AnyVtable_140890690)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_140890690(const bool& bValue)
        : pfnVtable(&sub_000000014063E3F0), pStorage08(nullptr)
    {
        *reinterpret_cast<bool*>(&pStorage08) = bValue;
    }
    __forceinline ~BasicAny_140890690() { pfnVtable(ANY_OP_DTOR, this, nullptr); }
    TypeInfo_140890690 Type() const
    {
        TypeInfo_140890690 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140890690 pfn = pfnVtable;
        return pfn(ANY_OP_CGET, this, nullptr);
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140890690
{
    BasicAny_140890690 tStorage;    // 0x00
    void (*pVtable)();              // 0x18
    TypeNode_140890690* pNode;      // 0x20

    __forceinline MetaAny_140890690() : tStorage(), pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_140890690(const bool& bValue)
        : tStorage(bValue), pVtable(&sub_000000014005F410), pNode((TypeNode_140890690*)sub_0000000140629D90())
    {
    }
    __forceinline MetaAny_140890690(MetaAny_140890690&& other)
        : tStorage(BasicAny_140890690::MoveTag()), pVtable(nullptr), pNode(nullptr)
    {
        
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        _ReadWriteBarrier();
        Swap_140890690(pVtable, other.pVtable);
        Swap_140890690(pNode, other.pNode);
    }
    __forceinline ~MetaAny_140890690()
    {
        if (pNode)
        {
            void (*pfnDtor)(void*) = pNode->pfnDtor;
            if (pfnDtor)
            {
                AnyVtable_140890690 pfn = tStorage.pfnVtable;
                pfnDtor(const_cast<void*>(pfn(ANY_OP_REF, &tStorage, nullptr)));
            } 
        }
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_140890690
{
    MetaAny_140890690 tAny;
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140890690
{
    TypeInfo_140890690 tInfo;
};
inline BaseNode_140890690* FindBase_140890690(const IsBase_140890690& tPredicate, TypeNode_140890690* pNode)
{
    return reinterpret_cast<BaseNode_140890690*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_140890690*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

inline BaseNode_140890690* FindBase2_140890690(TypeInfo_140890690 tInfo, TypeNode_140890690* pNode)
{
    return reinterpret_cast<BaseNode_140890690*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(&tInfo), reinterpret_cast<Info_140548C50*>(pNode)));
}

template <class T>
inline BaseNode_140890690* FindBase3_140890690(const T& tPred, TypeNode_140890690* pNode)
{
    return reinterpret_cast<BaseNode_140890690*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<T*>(&tPred)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// meta_any::try_cast<const Type>.
__forceinline const void* TryCast_140890690(const MetaAny_140890690* pAny, TypeInfo_140890690& tStored)
{
    if (pAny->pNode)
    {
        const TypeInfo_140890690 tInfo = ((TypeNode_140890690*)sub_000000014088A1C0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            new (&tStored) TypeInfo_140890690;
            pAny->tStorage.pfnVtable(ANY_OP_TYPE, &pAny->tStorage, &tStored);
            return tStored == GetTypeInfo_140890690() ? pAny->tStorage.Data() : nullptr;
        }
        BaseNode_140890690* pBase = FindBase_140890690(IsBase_140890690{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->tStorage.Data());
        }
    }
    return nullptr;
}

// The class as this getter sees it.
struct Class_140890690
{
    bool bValue;                    // 0x00
};

__forceinline MetaAny_140890690 Get_140890690(const Class_140890690* pClass)
{
    return pClass ? MetaAny_140890690(pClass->bValue) : MetaAny_140890690();
}

// 0x0000000140890690
MetaAny_140890690 sub_0000000140890690(MetaHandle_140890690 tInstance)
{
    TypeInfo_140890690 tStored{TypeInfo_140890690::NoInit()};
    const Class_140890690* pClass = (const Class_140890690*)TryCast_140890690(&tInstance.tAny, tStored);
    return pClass ? MetaAny_140890690(pClass->bValue) : MetaAny_140890690();
}
