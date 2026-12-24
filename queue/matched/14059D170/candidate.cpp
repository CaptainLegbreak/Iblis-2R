int sub_000000014059C0A0();   // 0x000000014059C0A0

struct Name_14059D170
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14059D170() : pData(nullptr), nSize(0) {}
};
struct Info_14059D170
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14059D170 tName;                          // 0x08

    Info_14059D170(int nSignature, int nType, Name_14059D170 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
bool sub_000000014059D250(void* pFunctor, void* pOther);   // 0x000000014059D250
struct Storage_14059D170
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares it through 0x14059D250 (3), hands
// out the pointer (5), installs itself with the payload (6, 7) and describes the type (8).
// 0x000000014059D170
void* sub_000000014059D170(int nOp, Storage_14059D170* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14059D170*>(pDst)->pfManager = (void*)&sub_000000014059D170;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14059D170*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return sub_000000014059D250(pSrc->pFunctor, pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_14059D170*>(pDst) = Info_14059D170(sub_000000014059C0A0(), sub_000000014059C0A0(), Name_14059D170());
        return nullptr;
    }
    }
    return nullptr;
}
