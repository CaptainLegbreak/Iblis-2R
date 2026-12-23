struct Storage_1405D1F30;
void* sub_00000001405D1F30(int nOp, Storage_1405D1F30* pSrc, void* pDst);   // 0x00000001405D1F30
struct Storage_1405D2040;
void* sub_00000001405D2040(int nOp, Storage_1405D2040* pSrc, void* pDst);   // 0x00000001405D2040

int sub_0000000140599DF0();   // 0x0000000140599DF0

struct Name_1405C7040
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405C7040() : pData(nullptr), nSize(0) {}
};
struct Info_1405C7040
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405C7040 tName;                         // 0x08

    Info_1405C7040(int nSignature, int nType, Name_1405C7040 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A vector of three floats, equal when all three components are.
struct Vector3_1405C7040
{
    float fX;
    float fY;
    float fZ;

    bool operator==(const Vector3_1405C7040& tOther) const { return fX == tOther.fX && fY == tOther.fY && fZ == tOther.fZ; }
};

// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1405C7040
{
    void* pfManager;                        // 0x00
    union
    {
        Vector3_1405C7040 tValue;                        // 0x08
        void* pFunctor;                     // 0x08
    };
};

// Whether the two vectors are equal.
inline bool Compare_1405C7040(const void* pLeft, const void* pRight)
{{
    return *static_cast<const Vector3_1405C7040*>(pLeft) == *static_cast<const Vector3_1405C7040*>(pRight);
}}

// The manager of a type-erased three-float vector stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
struct MetaAny_140548580;

// 0x00000001405C7040
void* sub_00000001405C7040(int nOp, const MetaAny_140548580* pAny, void* pDst)
{
    Storage_1405C7040* pSrc = (Storage_1405C7040*)pAny;
    Vector3_1405C7040* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1405C7040*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return Compare_1405C7040(pValue, pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1405C7040*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1405C7040*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D1F30 : (void*)&sub_00000001405D2040;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1405C7040*>(pDst) = Info_1405C7040(sub_0000000140599DF0(), sub_0000000140599DF0(), Name_1405C7040());
        return nullptr;
    }
    }
    return nullptr;
}

