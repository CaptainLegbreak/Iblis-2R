struct Storage_00000001407067F0;
struct Storage_1407067F0;
void* sub_00000001407067F0(int nOp, Storage_1407067F0* pSrc, void* pDst);   // 0x00000001407067F0

int sub_00000001407068C0();   // 0x00000001407068C0

struct Name_140706640
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140706640() : pData(nullptr), nSize(0) {}
};
struct Info_140706640
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140706640 tName;                          // 0x08

    Info_140706640(int nSignature, int nType, Name_140706640 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140706640
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140706640
void* sub_0000000140706640(int nOp, Storage_140706640* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140706640*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140706640 : (void*)&sub_00000001407067F0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140706640*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140706640*>(pDst) = Info_140706640(sub_00000001407068C0(), sub_00000001407068C0(), Name_140706640());
        return nullptr;
    }
    }
    return nullptr;
}
