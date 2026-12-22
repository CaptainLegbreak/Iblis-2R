// An EnTT basic_any manager for a meta_type held by const reference: copies the reference (0, 1), compares the
// types (3), hands out the const pointer (5), installs itself with the reference (6, 7) and describes the type (8).
struct StringView_1407016C0
{
    const char* szData;
    unsigned long long nLength;
    StringView_1407016C0() : szData(nullptr), nLength(0) {}
};
struct TypeInfo_1407016C0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1407016C0 tName;     // 0x08
    TypeInfo_1407016C0() : nIndex(0), nId(0), tName() {}
    TypeInfo_1407016C0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1407016C0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1407016C0& other) const { return nId == other.nId; }
};
int sub_0000000140599CD0();   // 0x0000000140599CD0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1407016C0 GetTypeInfo_1407016C0()
{
    const unsigned int nIndex = sub_0000000140599CD0();
    const unsigned int nId = sub_0000000140599CD0();
    return TypeInfo_1407016C0(nIndex, nId, StringView_1407016C0{});
}

struct TypeNode_1407016C0
{
    TypeInfo_1407016C0 tInfo;       // 0x00
};

// meta_type: a node pointer; two are equal when both are empty or both name the same type.
struct MetaType_1407016C0
{
    TypeNode_1407016C0* pNode;

    bool operator==(const MetaType_1407016C0& other) const
    {
        return (!pNode && !other.pNode) || (pNode && other.pNode && pNode->tInfo == other.pNode->tInfo);
    }
};

struct Storage_1407016C0
{
    void* pfManager;                        // 0x00
    const MetaType_1407016C0* pValue;       // 0x08
};

// 0x00000001407016C0
const void* sub_00000001407016C0(int nOp, const Storage_1407016C0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1407016C0*>(pDst)->pfManager = (void*)&sub_00000001407016C0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1407016C0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<const MetaType_1407016C0*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pValue;
    case 8:
        *static_cast<TypeInfo_1407016C0*>(pDst) = GetTypeInfo_1407016C0();
        return nullptr;
    }
    return nullptr;
}
