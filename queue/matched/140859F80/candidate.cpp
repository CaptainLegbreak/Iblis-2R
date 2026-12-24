struct Storage_000000014085A060;
struct Storage_14085A060;
void* sub_000000014085A060(int nOp, Storage_14085A060* pSrc, void* pDst);   // 0x000000014085A060

int sub_0000000140844180();   // 0x0000000140844180

struct Name_140859F80
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140859F80() : pData(nullptr), nSize(0) {}
};
struct Info_140859F80
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140859F80 tName;                          // 0x08

    Info_140859F80(int nSignature, int nType, Name_140859F80 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140859F80
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140859F80
void* sub_0000000140859F80(int nOp, Storage_140859F80* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140859F80*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140859F80 : (void*)&sub_000000014085A060;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140859F80*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140859F80*>(pDst) = Info_140859F80(sub_0000000140844180(), sub_0000000140844180(), Name_140859F80());
        return nullptr;
    }
    }
    return nullptr;
}
