struct Storage_140563490;
void* sub_0000000140563490(int nOp, Storage_140563490* pSrc, void* pDst);   // 0x0000000140563490

int sub_000000014052B4C0();   // 0x000000014052B4C0

struct Name_140563380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140563380() : pData(nullptr), nSize(0) {}
};
struct Info_140563380
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140563380 tName;                        // 0x08

    Info_140563380(int nSignature, int nType, Name_140563380 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_140563380 { float x, y, z; bool operator==(const Value_140563380& o) const { return x == o.x && y == o.y && z == o.z; } };
struct Storage_140563380
{
    void* pfManager;                        // 0x00
    Value_140563380* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x0000000140563380
void* sub_0000000140563380(int nOp, Storage_140563380* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140563380*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140563380 : (void*)&sub_0000000140563490;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140563380*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_140563380*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_140563380*>(pDst) = Info_140563380(sub_000000014052B4C0(), sub_000000014052B4C0(), Name_140563380());
        return nullptr;
    }
    }
    return nullptr;
}
