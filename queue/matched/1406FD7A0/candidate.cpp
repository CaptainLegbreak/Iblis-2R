// The manager of a type-erased value kept in place (a 4-byte value): copies it (0, 1), compares the storage with
// the target (3), hands out its address (4, 5), installs a pointer manager aimed at it (6, 7) and describes the type (8).
struct Storage_140700280;
void* sub_0000000140700280(int nOp, Storage_140700280* pSrc, void* pDst);   // 0x0000000140700280
struct Storage_140700360;
void* sub_0000000140700360(int nOp, Storage_140700360* pSrc, void* pDst);   // 0x0000000140700360

int sub_00000001406F5980();   // 0x00000001406F5980

struct Name_1406FD7A0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FD7A0() : pData(nullptr), nSize(0) {}
};
struct Info_1406FD7A0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FD7A0 tName;                   // 0x08

    Info_1406FD7A0(int nSignature, int nType, Name_1406FD7A0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1406FD7A0
{
    void* pfManager;                        // 0x00
    union
    {
        int nValue;                         // 0x08
        void* pFunctor;
    };
};

// 0x00000001406FD7A0
void* sub_00000001406FD7A0(int nOp, Storage_1406FD7A0* pSrc, void* pDst)
{
    int* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FD7A0*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1406FD7A0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1406FD7A0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140700280 : (void*)&sub_0000000140700360;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1406FD7A0*>(pDst) = Info_1406FD7A0(sub_00000001406F5980(), sub_00000001406F5980(), Name_1406FD7A0());
        return nullptr;
    }
    }
    return nullptr;
}
