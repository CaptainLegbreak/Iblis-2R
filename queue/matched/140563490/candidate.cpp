
int sub_000000014052B4C0();   // 0x000000014052B4C0

struct Name_140563490
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140563490() : pData(nullptr), nSize(0) {}
};
struct Info_140563490
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140563490 tName;                        // 0x08

    Info_140563490(int nSignature, int nType, Name_140563490 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_140563490 { float x, y, z; bool operator==(const Value_140563490& o) const { return x == o.x && y == o.y && z == o.z; } };
struct Storage_140563490
{
    void* pfManager;                        // 0x00
    Value_140563490* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x0000000140563490
void* sub_0000000140563490(int nOp, Storage_140563490* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140563490*>(pDst)->pfManager = (void*)&sub_0000000140563490;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140563490*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_140563490*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_140563490*>(pDst) = Info_140563490(sub_000000014052B4C0(), sub_000000014052B4C0(), Name_140563490());
        return nullptr;
    }
    }
    return nullptr;
}
