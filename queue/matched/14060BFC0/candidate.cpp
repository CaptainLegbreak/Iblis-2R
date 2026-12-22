struct Storage_14060C0B0;
void* sub_000000014060C0B0(int nOp, Storage_14060C0B0* pSrc, void* pDst);   // 0x000000014060C0B0

int sub_000000014060AF50();   // 0x000000014060AF50

struct Name_14060BFC0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14060BFC0() : pData(nullptr), nSize(0) {}
};
struct Info_14060BFC0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14060BFC0 tName;                        // 0x08

    Info_14060BFC0(int nSignature, int nType, Name_14060BFC0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_14060BFC0;
bool sub_000000014060C190(void* pValue, void* pOther);   // 0x000000014060C190
struct Storage_14060BFC0
{
    void* pfManager;                        // 0x00
    Value_14060BFC0* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x000000014060BFC0
void* sub_000000014060BFC0(int nOp, Storage_14060BFC0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14060BFC0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014060BFC0 : (void*)&sub_000000014060C0B0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14060BFC0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return sub_000000014060C190(pSrc->pValue, static_cast<Value_14060BFC0*>(pDst)) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_14060BFC0*>(pDst) = Info_14060BFC0(sub_000000014060AF50(), sub_000000014060AF50(), Name_14060BFC0());
        return nullptr;
    }
    }
    return nullptr;
}
