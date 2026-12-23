struct Storage_140549610;
void* sub_0000000140549610(int nOp, Storage_140549610* pSrc, void* pDst);   // 0x0000000140549610
struct Storage_140549700;
void* sub_0000000140549700(int nOp, Storage_140549700* pSrc, void* pDst);   // 0x0000000140549700

int sub_0000000140548300();   // 0x0000000140548300

struct Name_140549040
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140549040() : pData(nullptr), nSize(0) {}
};
struct Info_140549040
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140549040 tName;                         // 0x08

    Info_140549040(int nSignature, int nType, Name_140549040 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_140549040
{
    void* pfManager;                        // 0x00
    union
    {
        float fValue;                          // 0x08
        void* pFunctor;                     // 0x08
    };
};

// Whether the two floats are equal.
inline bool Compare_140549040(const void* pLeft, const void* pRight)
{
    return *static_cast<const float*>(pLeft) == *static_cast<const float*>(pRight);
}

// The manager of a type-erased float stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
struct MetaAny_140548580;

// 0x0000000140549040
void* sub_0000000140549040(int nOp, const MetaAny_140548580* pAny, void* pDst)
{
    Storage_140549040* pSrc = (Storage_140549040*)pAny;
    float* pValue = &pSrc->fValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_140549040*>(pDst)->fValue = *pValue;
        return nullptr;
    case 3:
        return Compare_140549040(pValue, pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_140549040*>(pDst)->pFunctor = pValue;
        static_cast<Storage_140549040*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140549610 : (void*)&sub_0000000140549700;
        return nullptr;
    case 8:
    {
        *static_cast<Info_140549040*>(pDst) = Info_140549040(sub_0000000140548300(), sub_0000000140548300(), Name_140549040());
        return nullptr;
    }
    }
    return nullptr;
}

