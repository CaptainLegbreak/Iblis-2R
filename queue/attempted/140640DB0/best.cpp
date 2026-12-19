struct Storage_0000000140640E90;
void* sub_0000000140640E90(int nOp, Storage_0000000140640E90* pSrc, void* pDst);   // 0x0000000140640E90

int sub_00000001406380D0();   // 0x00000001406380D0

struct Name_140640DB0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140640DB0() : pData(nullptr), nSize(0) {}
};
struct Info_140640DB0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140640DB0 tName;                          // 0x08

    Info_140640DB0(int nSignature, int nType, Name_140640DB0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Storage_140640DB0
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands
// out the pointer (4, 5), installs the manager with the payload (6, 7) and describes the type (8).
// 0x0000000140640DB0
void* sub_0000000140640DB0(int nOp, Storage_140640DB0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140640DB0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140640DB0 : (void*)&sub_0000000140640E90;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140640DB0*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return *static_cast<long long*>(pSrc->pFunctor) == *static_cast<long long*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pFunctor;
    case 8:
    {
        *static_cast<Info_140640DB0*>(pDst) = Info_140640DB0(sub_00000001406380D0(), sub_00000001406380D0(), Name_140640DB0());
        return nullptr;
    }
    }
    return nullptr;
}
