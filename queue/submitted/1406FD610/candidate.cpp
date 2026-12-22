// The manager of a type-erased value kept in place (a 4-byte value): copies it (0, 1), compares the storage with
// the target (3), hands out its address (4, 5), installs a pointer manager aimed at it (6, 7) and describes the type (8).
struct Storage_1406FFFF0;
void* sub_00000001406FFFF0(int nOp, Storage_1406FFFF0* pSrc, void* pDst);   // 0x00000001406FFFF0
struct Storage_1407000D0;
void* sub_00000001407000D0(int nOp, Storage_1407000D0* pSrc, void* pDst);   // 0x00000001407000D0

int sub_00000001406F5920();   // 0x00000001406F5920

struct Name_1406FD610
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FD610() : pData(nullptr), nSize(0) {}
};
struct Info_1406FD610
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FD610 tName;                   // 0x08

    Info_1406FD610(int nSignature, int nType, Name_1406FD610 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1406FD610
{
    void* pfManager;                        // 0x00
    union
    {
        int nValue;                         // 0x08
        void* pFunctor;
    };
};

// 0x00000001406FD610
void* sub_00000001406FD610(int nOp, Storage_1406FD610* pSrc, void* pDst)
{
    int* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FD610*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1406FD610*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1406FD610*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001406FFFF0 : (void*)&sub_00000001407000D0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1406FD610*>(pDst) = Info_1406FD610(sub_00000001406F5920(), sub_00000001406F5920(), Name_1406FD610());
        return nullptr;
    }
    }
    return nullptr;
}
