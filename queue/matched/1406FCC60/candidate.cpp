struct Storage_1406FF390;
void* sub_00000001406FF390(int nOp, Storage_1406FF390* pSrc, void* pDst);   // 0x00000001406FF390
struct Storage_1406FF4B0;
void* sub_00000001406FF4B0(int nOp, Storage_1406FF4B0* pSrc, void* pDst);   // 0x00000001406FF4B0

int sub_00000001406F5740();   // 0x00000001406F5740

struct Name_1406FCC60
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FCC60() : pData(nullptr), nSize(0) {}
};
struct Info_1406FCC60
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FCC60 tName;                         // 0x08

    Info_1406FCC60(int nSignature, int nType, Name_1406FCC60 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A vector of four floats, equal when all four components are.
struct Vector4_1406FCC60
{
    float fX;
    float fY;
    float fZ;
    float fW;

    bool operator==(const Vector4_1406FCC60& tOther) const
    {
        return fX == tOther.fX && fY == tOther.fY && fZ == tOther.fZ && fW == tOther.fW;
    }
};

// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1406FCC60
{
    void* pfManager;                        // 0x00
    union
    {
        Vector4_1406FCC60 tValue;                        // 0x08
        void* pFunctor;                     // 0x08
    };
};

// Whether the two vectors are equal.
inline bool Compare_1406FCC60(const void* pLeft, const void* pRight)
{{
    return *static_cast<const Vector4_1406FCC60*>(pLeft) == *static_cast<const Vector4_1406FCC60*>(pRight);
}}

// The manager of a type-erased four-float vector stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
struct MetaAny_140548580;

// 0x00000001406FCC60
void* sub_00000001406FCC60(int nOp, const MetaAny_140548580* pAny, void* pDst)
{
    Storage_1406FCC60* pSrc = (Storage_1406FCC60*)pAny;
    Vector4_1406FCC60* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FCC60*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return Compare_1406FCC60(pValue, pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1406FCC60*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1406FCC60*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001406FF390 : (void*)&sub_00000001406FF4B0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1406FCC60*>(pDst) = Info_1406FCC60(sub_00000001406F5740(), sub_00000001406F5740(), Name_1406FCC60());
        return nullptr;
    }
    }
    return nullptr;
}

