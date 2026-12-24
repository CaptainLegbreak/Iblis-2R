struct Storage_1408853D0;
void* sub_00000001408853D0(int nOp, Storage_1408853D0* pSrc, void* pDst);   // 0x00000001408853D0
struct Storage_1408854B0;
void* sub_00000001408854B0(int nOp, Storage_1408854B0* pSrc, void* pDst);   // 0x00000001408854B0

int sub_0000000140882F80();   // 0x0000000140882F80

struct Name_140884BC0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140884BC0() : pData(nullptr), nSize(0) {}
};
struct Info_140884BC0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140884BC0 tName;                        // 0x08

    Info_140884BC0(int nSignature, int nType, Name_140884BC0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
typedef int Value_140884BC0;
struct Storage_140884BC0
{
    void* pfManager;                        // 0x00
    Value_140884BC0 tValue;                      // 0x08
};
struct RefStorage_140884BC0
{
    void* pfManager;                        // 0x00
    Value_140884BC0* pValue;                     // 0x08
};

// The manager of a value held in place: copies it (0, 1), compares it (3), hands out its address (4, 5), makes a
// reference to it with one of the two reference managers (6, 7) and describes the type (8).
// 0x0000000140884BC0
void* sub_0000000140884BC0(int nOp, Storage_140884BC0* pSrc, void* pDst)
{
    Value_140884BC0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_140884BC0*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<Value_140884BC0*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_140884BC0*>(pDst)->pValue = pValue;
        static_cast<RefStorage_140884BC0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408853D0 : (void*)&sub_00000001408854B0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_140884BC0*>(pDst) = Info_140884BC0(sub_0000000140882F80(), sub_0000000140882F80(), Name_140884BC0());
        return nullptr;
    }
    }
    return nullptr;
}
