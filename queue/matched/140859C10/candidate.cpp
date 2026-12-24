struct Storage_000000014085B060;
struct Storage_14085B060;
void* sub_000000014085B060(int nOp, Storage_14085B060* pSrc, void* pDst);   // 0x000000014085B060

int sub_000000014085B4C0();   // 0x000000014085B4C0

struct Name_140859C10
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140859C10() : pData(nullptr), nSize(0) {}
};
struct Info_140859C10
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140859C10 tName;                          // 0x08

    Info_140859C10(int nSignature, int nType, Name_140859C10 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140859C10
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140859C10
void* sub_0000000140859C10(int nOp, Storage_140859C10* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140859C10*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140859C10 : (void*)&sub_000000014085B060;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140859C10*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140859C10*>(pDst) = Info_140859C10(sub_000000014085B4C0(), sub_000000014085B4C0(), Name_140859C10());
        return nullptr;
    }
    }
    return nullptr;
}
