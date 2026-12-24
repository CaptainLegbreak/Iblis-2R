struct Storage_140855650;
void* sub_0000000140855650(int nOp, Storage_140855650* pSrc, void* pDst);   // 0x0000000140855650

int sub_0000000140843E80();   // 0x0000000140843E80

struct Name_140855540
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140855540() : pData(nullptr), nSize(0) {}
};
struct Info_140855540
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140855540 tName;                        // 0x08

    Info_140855540(int nSignature, int nType, Name_140855540 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned long long n);
struct Value_140855540 { const char* pData; unsigned long long nSize; int Compare(const Value_140855540& o) const { unsigned long long n = o.nSize < nSize ? o.nSize : nSize; int r = n ? memcmp(pData, o.pData, n) : 0; if (!r) r = (int)nSize - (int)o.nSize; return r; } bool operator==(const Value_140855540& o) const { return Compare(o) == 0; } };
struct Storage_140855540
{
    void* pfManager;                        // 0x00
    Value_140855540* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x0000000140855540
void* sub_0000000140855540(int nOp, Storage_140855540* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140855540*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140855540 : (void*)&sub_0000000140855650;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140855540*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_140855540*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_140855540*>(pDst) = Info_140855540(sub_0000000140843E80(), sub_0000000140843E80(), Name_140855540());
        return nullptr;
    }
    }
    return nullptr;
}
