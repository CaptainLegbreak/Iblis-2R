struct Storage_1404DADB0;
void* sub_00000001404DADB0(int nOp, Storage_1404DADB0* pSrc, void* pDst);   // 0x00000001404DADB0
struct Storage_1404DAEA0;
void* sub_00000001404DAEA0(int nOp, Storage_1404DAEA0* pSrc, void* pDst);   // 0x00000001404DAEA0

int sub_00000001404D9AB0();   // 0x00000001404D9AB0

struct Name_1404DA7E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1404DA7E0() : pData(nullptr), nSize(0) {}
};
struct Info_1404DA7E0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1404DA7E0 tName;                         // 0x08

    Info_1404DA7E0(int nSignature, int nType, Name_1404DA7E0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1404DA7E0
{
    void* pfManager;                        // 0x00
    union
    {
        float fValue;                          // 0x08
        void* pFunctor;                     // 0x08
    };
};

// Whether the two floats are equal.
inline bool Compare_1404DA7E0(const void* pLeft, const void* pRight)
{
    return *static_cast<const float*>(pLeft) == *static_cast<const float*>(pRight);
}

// The manager of a type-erased float stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
struct MetaAny_1404D9D30;

// 0x00000001404DA7E0
void* sub_00000001404DA7E0(int nOp, const MetaAny_1404D9D30* pAny, void* pDst)
{
    Storage_1404DA7E0* pSrc = (Storage_1404DA7E0*)pAny;
    float* pValue = &pSrc->fValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1404DA7E0*>(pDst)->fValue = *pValue;
        return nullptr;
    case 3:
        return Compare_1404DA7E0(pValue, pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1404DA7E0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1404DA7E0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001404DADB0 : (void*)&sub_00000001404DAEA0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1404DA7E0*>(pDst) = Info_1404DA7E0(sub_00000001404D9AB0(), sub_00000001404D9AB0(), Name_1404DA7E0());
        return nullptr;
    }
    }
    return nullptr;
}

