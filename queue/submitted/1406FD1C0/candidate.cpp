struct Storage_1406FFBB0;
void* sub_00000001406FFBB0(int nOp, Storage_1406FFBB0* pSrc, void* pDst);   // 0x00000001406FFBB0
struct Storage_1406FFC90;
void* sub_00000001406FFC90(int nOp, Storage_1406FFC90* pSrc, void* pDst);   // 0x00000001406FFC90

int sub_00000001406F55C0();   // 0x00000001406F55C0

struct Name_1406FD1C0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FD1C0() : pData(nullptr), nSize(0) {}
};
struct Info_1406FD1C0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FD1C0 tName;                         // 0x08

    Info_1406FD1C0(int nSignature, int nType, Name_1406FD1C0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1406FD1C0
{
    void* pfManager;                        // 0x00
    union
    {
        unsigned long long nValue;                            // 0x08
        void* pFunctor;                     // 0x08
    };
};

// The manager of a type-erased unsigned long long stored in place: copies the value (0, 1), compares addresses (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
// 0x00000001406FD1C0
void* sub_00000001406FD1C0(int nOp, Storage_1406FD1C0* pSrc, void* pDst)
{
    unsigned long long* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FD1C0*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const unsigned long long*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1406FD1C0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1406FD1C0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001406FFBB0 : (void*)&sub_00000001406FFC90;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1406FD1C0*>(pDst) = Info_1406FD1C0(sub_00000001406F55C0(), sub_00000001406F55C0(), Name_1406FD1C0());
        return nullptr;
    }
    }
    return nullptr;
}

