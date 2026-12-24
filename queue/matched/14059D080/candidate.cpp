struct Storage_14059D170;
void* sub_000000014059D170(int nOp, Storage_14059D170* pSrc, void* pDst);   // 0x000000014059D170

int sub_000000014059C0A0();   // 0x000000014059C0A0

struct Name_14059D080
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14059D080() : pData(nullptr), nSize(0) {}
};
struct Info_14059D080
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14059D080 tName;                        // 0x08

    Info_14059D080(int nSignature, int nType, Name_14059D080 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_14059D080;
bool sub_000000014059D250(void* pValue, void* pOther);   // 0x000000014059D250
struct Storage_14059D080
{
    void* pfManager;                        // 0x00
    Value_14059D080* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x000000014059D080
void* sub_000000014059D080(int nOp, Storage_14059D080* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14059D080*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014059D080 : (void*)&sub_000000014059D170;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14059D080*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return sub_000000014059D250(pSrc->pValue, static_cast<Value_14059D080*>(pDst)) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_14059D080*>(pDst) = Info_14059D080(sub_000000014059C0A0(), sub_000000014059C0A0(), Name_14059D080());
        return nullptr;
    }
    }
    return nullptr;
}
