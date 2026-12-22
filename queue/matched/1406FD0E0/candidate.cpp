// The manager of a type-erased value kept in place (a 4-byte value): copies it (0, 1), compares the storage with
// the target (3), hands out its address (4, 5), installs a pointer manager aimed at it (6, 7) and describes the type (8).
struct Storage_1406FFA00;
void* sub_00000001406FFA00(int nOp, Storage_1406FFA00* pSrc, void* pDst);   // 0x00000001406FFA00
struct Storage_1406FFAE0;
void* sub_00000001406FFAE0(int nOp, Storage_1406FFAE0* pSrc, void* pDst);   // 0x00000001406FFAE0

int sub_000000014059A000();   // 0x000000014059A000

struct Name_1406FD0E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FD0E0() : pData(nullptr), nSize(0) {}
};
struct Info_1406FD0E0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FD0E0 tName;                   // 0x08

    Info_1406FD0E0(int nSignature, int nType, Name_1406FD0E0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_1406FD0E0
{
    void* pfManager;                        // 0x00
    union
    {
        int nValue;                         // 0x08
        void* pFunctor;
    };
};

// 0x00000001406FD0E0
void* sub_00000001406FD0E0(int nOp, Storage_1406FD0E0* pSrc, void* pDst)
{
    int* pValue = &pSrc->nValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1406FD0E0*>(pDst)->nValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1406FD0E0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1406FD0E0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001406FFA00 : (void*)&sub_00000001406FFAE0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1406FD0E0*>(pDst) = Info_1406FD0E0(sub_000000014059A000(), sub_000000014059A000(), Name_1406FD0E0());
        return nullptr;
    }
    }
    return nullptr;
}
