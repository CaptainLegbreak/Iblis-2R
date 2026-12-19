struct Storage_0000000140641670;
struct Storage_140641670;
void* sub_0000000140641670(int nOp, Storage_140641670* pSrc, void* pDst);   // 0x0000000140641670

int sub_0000000140641C70();   // 0x0000000140641C70

struct Name_140640A30
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140640A30() : pData(nullptr), nSize(0) {}
};
struct Info_140640A30
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140640A30 tName;                          // 0x08

    Info_140640A30(int nSignature, int nType, Name_140640A30 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140640A30
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140640A30
void* sub_0000000140640A30(int nOp, Storage_140640A30* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140640A30*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140640A30 : (void*)&sub_0000000140641670;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140640A30*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140640A30*>(pDst) = Info_140640A30(sub_0000000140641C70(), sub_0000000140641C70(), Name_140640A30());
        return nullptr;
    }
    }
    return nullptr;
}
