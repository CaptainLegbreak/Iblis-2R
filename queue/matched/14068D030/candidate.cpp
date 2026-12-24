struct Storage_14068F760;
void* sub_000000014068F760(int nOp, Storage_14068F760* pSrc, void* pDst);   // 0x000000014068F760
struct Storage_14068F880;
void* sub_000000014068F880(int nOp, Storage_14068F880* pSrc, void* pDst);   // 0x000000014068F880

int sub_0000000140685B10();   // 0x0000000140685B10

struct Name_14068D030
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068D030() : pData(nullptr), nSize(0) {}
};
struct Info_14068D030
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068D030 tName;                         // 0x08

    Info_14068D030(int nSignature, int nType, Name_14068D030 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A vector of four floats, equal when all four components are.
struct Vector4_14068D030
{
    float fX;
    float fY;
    float fZ;
    float fW;

    bool operator==(const Vector4_14068D030& tOther) const
    {
        return fX == tOther.fX && fY == tOther.fY && fZ == tOther.fZ && fW == tOther.fW;
    }
};

// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_14068D030
{
    void* pfManager;                        // 0x00
    union
    {
        Vector4_14068D030 tValue;                        // 0x08
        void* pFunctor;                     // 0x08
    };
};

// Whether the two vectors are equal.
inline bool Compare_14068D030(const void* pLeft, const void* pRight)
{{
    return *static_cast<const Vector4_14068D030*>(pLeft) == *static_cast<const Vector4_14068D030*>(pRight);
}}

// The manager of a type-erased four-float vector stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
struct MetaAny_1404D9D30;

// 0x000000014068D030
void* sub_000000014068D030(int nOp, const MetaAny_1404D9D30* pAny, void* pDst)
{
    Storage_14068D030* pSrc = (Storage_14068D030*)pAny;
    Vector4_14068D030* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14068D030*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return Compare_14068D030(pValue, pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_14068D030*>(pDst)->pFunctor = pValue;
        static_cast<Storage_14068D030*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014068F760 : (void*)&sub_000000014068F880;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14068D030*>(pDst) = Info_14068D030(sub_0000000140685B10(), sub_0000000140685B10(), Name_14068D030());
        return nullptr;
    }
    }
    return nullptr;
}

