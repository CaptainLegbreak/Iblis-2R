// An EnTT basic_any manager for a meta_type held by const reference: copies the reference (0, 1), compares the
// types (3), hands out the const pointer (5), installs itself with the reference (6, 7) and describes the type (8).
struct StringView_140691A90
{
    const char* szData;
    unsigned long long nLength;
    StringView_140691A90() : szData(nullptr), nLength(0) {}
};
struct TypeInfo_140691A90
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140691A90 tName;     // 0x08
    TypeInfo_140691A90() : nIndex(0), nId(0), tName() {}
    TypeInfo_140691A90(unsigned int nIndexIn, unsigned int nIdIn, StringView_140691A90 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140691A90& other) const { return nId == other.nId; }
};
int sub_000000014052B3A0();   // 0x000000014052B3A0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140691A90 GetTypeInfo_140691A90()
{
    const unsigned int nIndex = sub_000000014052B3A0();
    const unsigned int nId = sub_000000014052B3A0();
    return TypeInfo_140691A90(nIndex, nId, StringView_140691A90{});
}

struct TypeNode_140691A90
{
    TypeInfo_140691A90 tInfo;       // 0x00
};

// meta_type: a node pointer; two are equal when both are empty or both name the same type.
struct MetaType_140691A90
{
    TypeNode_140691A90* pNode;

    bool operator==(const MetaType_140691A90& other) const
    {
        return (!pNode && !other.pNode) || (pNode && other.pNode && pNode->tInfo == other.pNode->tInfo);
    }
};

struct Storage_140691A90
{
    void* pfManager;                        // 0x00
    const MetaType_140691A90* pValue;       // 0x08
};

// 0x0000000140691A90
const void* sub_0000000140691A90(int nOp, const Storage_140691A90* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140691A90*>(pDst)->pfManager = (void*)&sub_0000000140691A90;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140691A90*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<const MetaType_140691A90*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pValue;
    case 8:
        *static_cast<TypeInfo_140691A90*>(pDst) = GetTypeInfo_140691A90();
        return nullptr;
    }
    return nullptr;
}
