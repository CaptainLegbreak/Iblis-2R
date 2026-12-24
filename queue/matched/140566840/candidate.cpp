struct Storage_000000014056E500;
struct Storage_14056E500;
void* sub_000000014056E500(int nOp, Storage_14056E500* pSrc, void* pDst);   // 0x000000014056E500

int sub_0000000140570830();   // 0x0000000140570830

struct Name_140566840
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140566840() : pData(nullptr), nSize(0) {}
};
struct Info_140566840
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140566840 tName;                          // 0x08

    Info_140566840(int nSignature, int nType, Name_140566840 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140566840
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140566840
void* sub_0000000140566840(int nOp, Storage_140566840* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140566840*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140566840 : (void*)&sub_000000014056E500;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140566840*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140566840*>(pDst) = Info_140566840(sub_0000000140570830(), sub_0000000140570830(), Name_140566840());
        return nullptr;
    }
    }
    return nullptr;
}
