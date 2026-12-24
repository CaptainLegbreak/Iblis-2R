struct Storage_0000000140562FD0;
struct Storage_140562FD0;
void* sub_0000000140562FD0(int nOp, Storage_140562FD0* pSrc, void* pDst);   // 0x0000000140562FD0

int sub_000000014056BE20();   // 0x000000014056BE20

struct Name_140557B90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140557B90() : pData(nullptr), nSize(0) {}
};
struct Info_140557B90
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140557B90 tName;                          // 0x08

    Info_140557B90(int nSignature, int nType, Name_140557B90 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140557B90
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140557B90
void* sub_0000000140557B90(int nOp, Storage_140557B90* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140557B90*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140557B90 : (void*)&sub_0000000140562FD0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140557B90*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140557B90*>(pDst) = Info_140557B90(sub_000000014056BE20(), sub_000000014056BE20(), Name_140557B90());
        return nullptr;
    }
    }
    return nullptr;
}
