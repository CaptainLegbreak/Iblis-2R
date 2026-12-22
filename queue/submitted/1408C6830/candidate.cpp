struct Storage_1408C6940;
void* sub_00000001408C6940(int nOp, Storage_1408C6940* pSrc, void* pDst);   // 0x00000001408C6940

int sub_00000001408B5220();   // 0x00000001408B5220

struct Name_1408C6830
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C6830() : pData(nullptr), nSize(0) {}
};
struct Info_1408C6830
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C6830 tName;                        // 0x08

    Info_1408C6830(int nSignature, int nType, Name_1408C6830 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned long long n);
struct Value_1408C6830 { const char* pData; unsigned long long nSize; int Compare(const Value_1408C6830& o) const { unsigned long long n = o.nSize < nSize ? o.nSize : nSize; int r = n ? memcmp(pData, o.pData, n) : 0; if (!r) r = (int)nSize - (int)o.nSize; return r; } bool operator==(const Value_1408C6830& o) const { return Compare(o) == 0; } };
struct Storage_1408C6830
{
    void* pfManager;                        // 0x00
    Value_1408C6830* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x00000001408C6830
void* sub_00000001408C6830(int nOp, Storage_1408C6830* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_1408C6830*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408C6830 : (void*)&sub_00000001408C6940;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_1408C6830*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_1408C6830*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_1408C6830*>(pDst) = Info_1408C6830(sub_00000001408B5220(), sub_00000001408B5220(), Name_1408C6830());
        return nullptr;
    }
    }
    return nullptr;
}
