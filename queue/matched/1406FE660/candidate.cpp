// An EnTT basic_any manager for a meta_type held in place: copies it (0, 1), compares the types (3),
// hands out its address (4, 5), makes a reference to it (6) or a the const-reference manager (7) with the reference and describes
// the type (8).
struct StringView_1407015B0
{
    const char* szData;
    unsigned long long nLength;
    StringView_1407015B0() : szData(nullptr), nLength(0) {}
};
struct TypeInfo_1407015B0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1407015B0 tName;     // 0x08
    TypeInfo_1407015B0() : nIndex(0), nId(0), tName() {}
    TypeInfo_1407015B0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1407015B0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1407015B0& other) const { return nId == other.nId; }
};
int sub_0000000140599CD0();   // 0x0000000140599CD0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1407015B0 GetTypeInfo_1407015B0()
{
    const unsigned int nIndex = sub_0000000140599CD0();
    const unsigned int nId = sub_0000000140599CD0();
    return TypeInfo_1407015B0(nIndex, nId, StringView_1407015B0{});
}

struct TypeNode_1407015B0
{
    TypeInfo_1407015B0 tInfo;       // 0x00
};

// meta_type: a node pointer; two are equal when both are empty or both name the same type.
struct MetaType_1407015B0
{
    TypeNode_1407015B0* pNode;

    bool operator==(const MetaType_1407015B0& other) const
    {
        return (!pNode && !other.pNode) || (pNode && other.pNode && pNode->tInfo == other.pNode->tInfo);
    }
};

struct Storage_1407015B0;
const void* sub_00000001407015B0(int nOp, const Storage_1407015B0* pSrc, void* pDst);   // 0x00000001407015B0
struct Storage_1407016C0;
const void* sub_00000001407016C0(int nOp, const Storage_1407016C0* pSrc, void* pDst);   // 0x00000001407016C0
struct Storage_1406FE660
{
    void* pfManager;                        // 0x00
    union
    {
        MetaType_1407015B0 tValue;          // 0x08
        const MetaType_1407015B0* pValue;   // 0x08
    };
};
// 0x00000001406FE660
const void* sub_00000001406FE660(int nOp, const Storage_1406FE660* pSrc, void* pDst)
{
    const MetaType_1407015B0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FE660*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const MetaType_1407015B0*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1406FE660*>(pDst)->pValue = pValue;
        static_cast<Storage_1406FE660*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001407015B0 : (void*)&sub_00000001407016C0;
        return nullptr;
    case 8:
        *static_cast<TypeInfo_1407015B0*>(pDst) = GetTypeInfo_1407015B0();
        return nullptr;
    }
    return nullptr;
}
