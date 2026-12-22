struct Storage_1407006C0;
void* sub_00000001407006C0(int nOp, Storage_1407006C0* pSrc, void* pDst);   // 0x00000001407006C0
struct Storage_1407007C0;
void* sub_00000001407007C0(int nOp, Storage_1407007C0* pSrc, void* pDst);   // 0x00000001407007C0

int sub_00000001406F5680();   // 0x00000001406F5680

struct Name_1406FDA10
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FDA10() : pData(nullptr), nSize(0) {}
};
struct Info_1406FDA10
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FDA10 tName;                         // 0x08

    Info_1406FDA10(int nSignature, int nType, Name_1406FDA10 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1406FDA10
{
    void* pfManager;                        // 0x00
    union
    {
        float fValue;                            // 0x08
        void* pFunctor;                     // 0x08
    };
};

// Whether the two values are equal.
inline bool Compare_1406FDA10(const void* pLeft, const void* pRight)
{{
    return *static_cast<const float*>(pLeft) == *static_cast<const float*>(pRight);
}}

// The manager of a type-erased float stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
// 0x00000001406FDA10
void* sub_00000001406FDA10(int nOp, Storage_1406FDA10* pSrc, void* pDst)
{
    float* pValue = &pSrc->fValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FDA10*>(pDst)->fValue = *pValue;
        return nullptr;
    case 3:
        return Compare_1406FDA10(pValue, pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1406FDA10*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1406FDA10*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001407006C0 : (void*)&sub_00000001407007C0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1406FDA10*>(pDst) = Info_1406FDA10(sub_00000001406F5680(), sub_00000001406F5680(), Name_1406FDA10());
        return nullptr;
    }
    }
    return nullptr;
}

