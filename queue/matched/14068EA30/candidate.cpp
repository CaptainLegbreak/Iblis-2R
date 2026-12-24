// An EnTT basic_any manager for a meta_type held in place: copies it (0, 1), compares the types (3),
// hands out its address (4, 5), makes a reference to it (6) or a the const-reference manager (7) with the reference and describes
// the type (8).
struct StringView_140691980
{
    const char* szData;
    unsigned long long nLength;
    StringView_140691980() : szData(nullptr), nLength(0) {}
};
struct TypeInfo_140691980
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140691980 tName;     // 0x08
    TypeInfo_140691980() : nIndex(0), nId(0), tName() {}
    TypeInfo_140691980(unsigned int nIndexIn, unsigned int nIdIn, StringView_140691980 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140691980& other) const { return nId == other.nId; }
};
int sub_000000014052B3A0();   // 0x000000014052B3A0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140691980 GetTypeInfo_140691980()
{
    const unsigned int nIndex = sub_000000014052B3A0();
    const unsigned int nId = sub_000000014052B3A0();
    return TypeInfo_140691980(nIndex, nId, StringView_140691980{});
}

struct TypeNode_140691980
{
    TypeInfo_140691980 tInfo;       // 0x00
};

// meta_type: a node pointer; two are equal when both are empty or both name the same type.
struct MetaType_140691980
{
    TypeNode_140691980* pNode;

    bool operator==(const MetaType_140691980& other) const
    {
        return (!pNode && !other.pNode) || (pNode && other.pNode && pNode->tInfo == other.pNode->tInfo);
    }
};

struct Storage_140691980;
const void* sub_0000000140691980(int nOp, const Storage_140691980* pSrc, void* pDst);   // 0x0000000140691980
struct Storage_140691A90;
const void* sub_0000000140691A90(int nOp, const Storage_140691A90* pSrc, void* pDst);   // 0x0000000140691A90
struct Storage_14068EA30
{
    void* pfManager;                        // 0x00
    union
    {
        MetaType_140691980 tValue;          // 0x08
        const MetaType_140691980* pValue;   // 0x08
    };
};
// 0x000000014068EA30
const void* sub_000000014068EA30(int nOp, const Storage_14068EA30* pSrc, void* pDst)
{
    const MetaType_140691980* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14068EA30*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const MetaType_140691980*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_14068EA30*>(pDst)->pValue = pValue;
        static_cast<Storage_14068EA30*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140691980 : (void*)&sub_0000000140691A90;
        return nullptr;
    case 8:
        *static_cast<TypeInfo_140691980*>(pDst) = GetTypeInfo_140691980();
        return nullptr;
    }
    return nullptr;
}
