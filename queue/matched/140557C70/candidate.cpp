struct Storage_00000001405630A0;
struct Storage_1405630A0;
void* sub_00000001405630A0(int nOp, Storage_1405630A0* pSrc, void* pDst);   // 0x00000001405630A0

int sub_000000014056BDC0();   // 0x000000014056BDC0

struct Name_140557C70
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140557C70() : pData(nullptr), nSize(0) {}
};
struct Info_140557C70
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140557C70 tName;                          // 0x08

    Info_140557C70(int nSignature, int nType, Name_140557C70 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140557C70
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140557C70
void* sub_0000000140557C70(int nOp, Storage_140557C70* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140557C70*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140557C70 : (void*)&sub_00000001405630A0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140557C70*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140557C70*>(pDst) = Info_140557C70(sub_000000014056BDC0(), sub_000000014056BDC0(), Name_140557C70());
        return nullptr;
    }
    }
    return nullptr;
}
