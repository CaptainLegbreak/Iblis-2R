struct Storage_140563380;
void* sub_0000000140563380(int nOp, Storage_140563380* pSrc, void* pDst);   // 0x0000000140563380
struct Storage_140563490;
void* sub_0000000140563490(int nOp, Storage_140563490* pSrc, void* pDst);   // 0x0000000140563490

int sub_000000014052B4C0();   // 0x000000014052B4C0

struct Name_140558490
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140558490() : pData(nullptr), nSize(0) {}
};
struct Info_140558490
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140558490 tName;                         // 0x08

    Info_140558490(int nSignature, int nType, Name_140558490 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A vector of three floats, equal when all three components are.
struct Vector3_140558490
{
    float fX;
    float fY;
    float fZ;

    bool operator==(const Vector3_140558490& tOther) const { return fX == tOther.fX && fY == tOther.fY && fZ == tOther.fZ; }
};

// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_140558490
{
    void* pfManager;                        // 0x00
    union
    {
        Vector3_140558490 tValue;                        // 0x08
        void* pFunctor;                     // 0x08
    };
};

// Whether the two vectors are equal.
inline bool Compare_140558490(const void* pLeft, const void* pRight)
{{
    return *static_cast<const Vector3_140558490*>(pLeft) == *static_cast<const Vector3_140558490*>(pRight);
}}

// The manager of a type-erased three-float vector stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
struct MetaAny_1404D9D30;

// 0x0000000140558490
void* sub_0000000140558490(int nOp, const MetaAny_1404D9D30* pAny, void* pDst)
{
    Storage_140558490* pSrc = (Storage_140558490*)pAny;
    Vector3_140558490* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_140558490*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return Compare_140558490(pValue, pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_140558490*>(pDst)->pFunctor = pValue;
        static_cast<Storage_140558490*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140563380 : (void*)&sub_0000000140563490;
        return nullptr;
    case 8:
    {
        *static_cast<Info_140558490*>(pDst) = Info_140558490(sub_000000014052B4C0(), sub_000000014052B4C0(), Name_140558490());
        return nullptr;
    }
    }
    return nullptr;
}

