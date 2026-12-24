struct Storage_0000000140564020;
struct Storage_140564020;
void* sub_0000000140564020(int nOp, Storage_140564020* pSrc, void* pDst);   // 0x0000000140564020

int sub_000000014052B5E0();   // 0x000000014052B5E0

struct Name_140563F40
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140563F40() : pData(nullptr), nSize(0) {}
};
struct Info_140563F40
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140563F40 tName;                          // 0x08

    Info_140563F40(int nSignature, int nType, Name_140563F40 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140563F40
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140563F40
void* sub_0000000140563F40(int nOp, Storage_140563F40* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140563F40*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140563F40 : (void*)&sub_0000000140564020;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140563F40*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140563F40*>(pDst) = Info_140563F40(sub_000000014052B5E0(), sub_000000014052B5E0(), Name_140563F40());
        return nullptr;
    }
    }
    return nullptr;
}
