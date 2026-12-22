struct Storage_14083C730;
void* sub_000000014083C730(int nOp, Storage_14083C730* pSrc, void* pDst);   // 0x000000014083C730
struct Storage_14083C810;
void* sub_000000014083C810(int nOp, Storage_14083C810* pSrc, void* pDst);   // 0x000000014083C810

int sub_00000001408350C0();   // 0x00000001408350C0

struct Name_14083BA40
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14083BA40() : pData(nullptr), nSize(0) {}
};
struct Info_14083BA40
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14083BA40 tName;                        // 0x08

    Info_14083BA40(int nSignature, int nType, Name_14083BA40 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
typedef int Value_14083BA40;
struct Storage_14083BA40
{
    void* pfManager;                        // 0x00
    Value_14083BA40 tValue;                      // 0x08
};
struct RefStorage_14083BA40
{
    void* pfManager;                        // 0x00
    Value_14083BA40* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x000000014083BA40
void* sub_000000014083BA40(int nOp, Storage_14083BA40* pSrc, void* pDst)
{
    Value_14083BA40* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_14083BA40*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<int*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_14083BA40*>(pDst)->pValue = pValue;
        static_cast<RefStorage_14083BA40*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014083C730 : (void*)&sub_000000014083C810;
        return nullptr;
    case 8:
    {
        *static_cast<Info_14083BA40*>(pDst) = Info_14083BA40(sub_00000001408350C0(), sub_00000001408350C0(), Name_14083BA40());
        return nullptr;
    }
    }
    return nullptr;
}
