#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// EnTT meta: meta_getter<Type, &Type::member> for a bool member: a meta_any holding a copy of the member, or an empty one
// when the instance is not a Type. The handle is taken by value and destroyed here.
struct StringView_14081F290
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14081F290
{
    struct NoInit {};
    explicit TypeInfo_14081F290(NoInit) {}
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14081F290 tName;     // 0x08
    TypeInfo_14081F290() : nIndex(0), nId(0), tName() {}
    TypeInfo_14081F290(unsigned int nIndexIn, unsigned int nIdIn, StringView_14081F290 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14081F290& other) const { return nId == other.nId; }
};
extern int g_0000000141E7D6F4;   // 0x0000000141E7D6F4
int sub_0000000140562010();   // 0x0000000140562010

// type_seq<Type>: the type's index from the shared counter, taken on first use.
__forceinline unsigned int GetTypeIndex_14081F290()
{
    static int s_nIndex = g_0000000141E7D6F4++;
    return s_nIndex;
}

// type_id<Type>(): its index, its id and an empty name.
__forceinline TypeInfo_14081F290 GetTypeInfo_14081F290()
{
    const unsigned int nIndex = GetTypeIndex_14081F290();
    const unsigned int nId = sub_0000000140562010();
    return TypeInfo_14081F290(nIndex, nId, StringView_14081F290{});
}

// The meta type node: its type info first, the destructor function at +0x90.
struct TypeNode_14081F290
{
    TypeInfo_14081F290 tInfo;       // 0x00
    char unk0x18[0x78];             // 0x18
    void (*pfnDtor)(void*);         // 0x90
};
struct Object_140818E20;
Object_140818E20* sub_0000000140818E20();   // 0x0000000140818E20
struct Object_1405BA420;
Object_1405BA420* sub_00000001405BA420();   // 0x00000001405BA420

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_14081F290
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_14081F290
{
    ANY_OP_DTOR = 2,
    ANY_OP_REF = 4,
    ANY_OP_CGET = 5,
    ANY_OP_TYPE = 8,
};

struct BasicAny_14081F290;
typedef const void* (*AnyVtable_14081F290)(int nOp, const BasicAny_14081F290* pAny, void* pOther);
int sub_0000000140078600();   // 0x0000000140078600
const void* sub_00000001405CEA80(int nOp, const BasicAny_14081F290* pAny, void* pOther);   // 0x00000001405CEA80
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

template <class T>
inline void Swap_14081F290(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14081F290
{
    AnyVtable_14081F290 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10

    struct MoveTag {};
    __forceinline explicit BasicAny_14081F290(MoveTag)
    {
        pfnVtable = (AnyVtable_14081F290)&sub_0000000140078600;
        _ReadWriteBarrier();
        pStorage08 = nullptr;
    }
    __forceinline BasicAny_14081F290()
    {
        pfnVtable = (AnyVtable_14081F290)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_14081F290(const bool& bValue)
        : pfnVtable(&sub_00000001405CEA80), pStorage08(nullptr)
    {
        *reinterpret_cast<bool*>(&pStorage08) = bValue;
    }
    __forceinline ~BasicAny_14081F290() { pfnVtable(ANY_OP_DTOR, this, nullptr); }
    TypeInfo_14081F290 Type() const
    {
        TypeInfo_14081F290 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_14081F290 pfn = pfnVtable;
        return pfn(ANY_OP_CGET, this, nullptr);
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14081F290
{
    BasicAny_14081F290 tStorage;    // 0x00
    void (*pVtable)();              // 0x18
    TypeNode_14081F290* pNode;      // 0x20

    __forceinline MetaAny_14081F290() : tStorage(), pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_14081F290(const bool& bValue)
        : tStorage(bValue), pVtable(&sub_0000000140063C80), pNode((TypeNode_14081F290*)sub_00000001405BA420())
    {
    }
    __forceinline MetaAny_14081F290(MetaAny_14081F290&& other)
        : tStorage(BasicAny_14081F290::MoveTag()), pVtable(nullptr), pNode(nullptr)
    {
        
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        _ReadWriteBarrier();
        Swap_14081F290(pVtable, other.pVtable);
        Swap_14081F290(pNode, other.pNode);
    }
    __forceinline ~MetaAny_14081F290()
    {
        if (pNode)
        {
            void (*pfnDtor)(void*) = pNode->pfnDtor;
            if (pfnDtor)
            {
                AnyVtable_14081F290 pfn = tStorage.pfnVtable;
                pfnDtor(const_cast<void*>(pfn(ANY_OP_REF, &tStorage, nullptr)));
            } 
        }
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14081F290
{
    MetaAny_14081F290 tAny;
};

// The find_if predicate: it captures the type info by value.
struct IsBase_14081F290
{
    TypeInfo_14081F290 tInfo;
};
inline BaseNode_14081F290* FindBase_14081F290(const IsBase_14081F290& tPredicate, TypeNode_14081F290* pNode)
{
    return reinterpret_cast<BaseNode_14081F290*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_14081F290*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

inline BaseNode_14081F290* FindBase2_14081F290(TypeInfo_14081F290 tInfo, TypeNode_14081F290* pNode)
{
    return reinterpret_cast<BaseNode_14081F290*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(&tInfo), reinterpret_cast<Info_1404DA400*>(pNode)));
}

template <class T>
inline BaseNode_14081F290* FindBase3_14081F290(const T& tPred, TypeNode_14081F290* pNode)
{
    return reinterpret_cast<BaseNode_14081F290*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<T*>(&tPred)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// meta_any::try_cast<const Type>.
__forceinline const void* TryCast_14081F290(const MetaAny_14081F290* pAny, TypeInfo_14081F290& tStored)
{
    if (pAny->pNode)
    {
        const TypeInfo_14081F290 tInfo = ((TypeNode_14081F290*)sub_0000000140818E20())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            new (&tStored) TypeInfo_14081F290;
            pAny->tStorage.pfnVtable(ANY_OP_TYPE, &pAny->tStorage, &tStored);
            return tStored == GetTypeInfo_14081F290() ? pAny->tStorage.Data() : nullptr;
        }
        BaseNode_14081F290* pBase = FindBase_14081F290(IsBase_14081F290{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->tStorage.Data());
        }
    }
    return nullptr;
}

// The class as this getter sees it.
struct Class_14081F290
{
    bool bValue;                    // 0x00
};

__forceinline MetaAny_14081F290 Get_14081F290(const Class_14081F290* pClass)
{
    return pClass ? MetaAny_14081F290(pClass->bValue) : MetaAny_14081F290();
}

// 0x000000014081F290
MetaAny_14081F290 sub_000000014081F290(MetaHandle_14081F290 tInstance)
{
    TypeInfo_14081F290 tStored{TypeInfo_14081F290::NoInit()};
    const Class_14081F290* pClass = (const Class_14081F290*)TryCast_14081F290(&tInstance.tAny, tStored);
    return pClass ? MetaAny_14081F290(pClass->bValue) : MetaAny_14081F290();
}
