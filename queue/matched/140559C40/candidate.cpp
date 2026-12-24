struct Storage_1405640F0;
void* sub_00000001405640F0(int nOp, Storage_1405640F0* pSrc, void* pDst);   // 0x00000001405640F0
struct Storage_1405641D0;
void* sub_00000001405641D0(int nOp, Storage_1405641D0* pSrc, void* pDst);   // 0x00000001405641D0

int sub_000000014052CFC0();   // 0x000000014052CFC0

struct Name_1404D1460
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1404D1460() : pData(nullptr), nSize(0) {}
};
struct Info_1404D1460
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1404D1460 tName;                          // 0x08

    Info_1404D1460(int nSignature, int nType, Name_1404D1460 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};

// A 16-byte value.
struct Value_140559C40
{
    unsigned long long aWords[2];
};

// A type-erased value: its manager and a 16-byte value stored in place.
struct Storage_140559C40
{
    void* pfManager;                        // 0x00
    Value_140559C40 tValue;                 // 0x08
};

// A type-erased reference: its manager and the referenced value.
struct RefStorage_140559C40
{
    void* pfManager;                        // 0x00
    Value_140559C40* pValue;                          // 0x08
};

// The manager of a type-erased 16-byte value stored in place: copies the value (0, 1), compares addresses (3), hands out
// the value's address (4, 5), makes a reference to it (6, 7) and describes the type (8).
// 0x0000000140559C40
void* sub_0000000140559C40(int nOp, Storage_140559C40* pSrc, void* pDst)
{
    Value_140559C40* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        {
        const Value_140559C40 tCopy = *pValue;
        static_cast<Storage_140559C40*>(pDst)->tValue = tCopy;
    }
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<RefStorage_140559C40*>(pDst)->pValue = pValue;
        static_cast<RefStorage_140559C40*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405640F0 : (void*)&sub_00000001405641D0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1404D1460*>(pDst) = Info_1404D1460(sub_000000014052CFC0(), sub_000000014052CFC0(), Name_1404D1460());
        return nullptr;
    }
    }
    return nullptr;
}
