
int sub_0000000140548300();   // 0x0000000140548300

struct Name_140549700
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140549700() : pData(nullptr), nSize(0) {}
};
struct Info_140549700
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140549700 tName;                        // 0x08

    Info_140549700(int nSignature, int nType, Name_140549700 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_140549700 { float x; bool operator==(const Value_140549700& o) const { return x == o.x; } };
struct Storage_140549700
{
    void* pfManager;                        // 0x00
    Value_140549700* pValue;                     // 0x08
};

// The manager of a value held by const reference: copies the reference (0, 1), compares the value (3), hands out the
// const pointer (5 only), installs itself with the reference (6, 7) and describes the type (8).
// 0x0000000140549700
void* sub_0000000140549700(int nOp, Storage_140549700* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140549700*>(pDst)->pfManager = (void*)&sub_0000000140549700;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140549700*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_140549700*>(pDst) ? pDst : nullptr;
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_140549700*>(pDst) = Info_140549700(sub_0000000140548300(), sub_0000000140548300(), Name_140549700());
        return nullptr;
    }
    }
    return nullptr;
}
