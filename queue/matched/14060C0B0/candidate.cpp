int sub_000000014060AF50();   // 0x000000014060AF50

struct Name_14060C0B0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14060C0B0() : pData(nullptr), nSize(0) {}
};
struct Info_14060C0B0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14060C0B0 tName;                          // 0x08

    Info_14060C0B0(int nSignature, int nType, Name_14060C0B0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
bool sub_000000014060C190(void* pFunctor, void* pOther);   // 0x000000014060C190
struct Storage_14060C0B0
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares it through 0x14060C190 (3), hands
// out the pointer (5), installs itself with the payload (6, 7) and describes the type (8).
// 0x000000014060C0B0
void* sub_000000014060C0B0(int nOp, Storage_14060C0B0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14060C0B0*>(pDst)->pfManager = (void*)&sub_000000014060C0B0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14060C0B0*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return sub_000000014060C190(pSrc->pFunctor, pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14060C0B0*>(pDst) = Info_14060C0B0(sub_000000014060AF50(), sub_000000014060AF50(), Name_14060C0B0());
        return nullptr;
    }
    }
    return nullptr;
}
