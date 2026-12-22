struct Storage_1408C6B50;
void* sub_00000001408C6B50(int nOp, Storage_1408C6B50* pSrc, void* pDst);   // 0x00000001408C6B50

int sub_00000001408B5280();   // 0x00000001408B5280

struct Name_1408C6A40
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C6A40() : pData(nullptr), nSize(0) {}
};
struct Info_1408C6A40
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C6A40 tName;                        // 0x08

    Info_1408C6A40(int nSignature, int nType, Name_1408C6A40 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned long long n);
struct Value_1408C6A40 { const char* pData; unsigned long long nSize; int Compare(const Value_1408C6A40& o) const { unsigned long long n = o.nSize < nSize ? o.nSize : nSize; int r = n ? memcmp(pData, o.pData, n) : 0; if (!r) r = (int)nSize - (int)o.nSize; return r; } bool operator==(const Value_1408C6A40& o) const { return Compare(o) == 0; } };
struct Storage_1408C6A40
{
    void* pfManager;                        // 0x00
    Value_1408C6A40* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x00000001408C6A40
void* sub_00000001408C6A40(int nOp, Storage_1408C6A40* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1408C6A40*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408C6A40 : (void*)&sub_00000001408C6B50;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1408C6A40*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_1408C6A40*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_1408C6A40*>(pDst) = Info_1408C6A40(sub_00000001408B5280(), sub_00000001408B5280(), Name_1408C6A40());
        return nullptr;
    }
    }
    return nullptr;
}
