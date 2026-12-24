struct Storage_140563280;
void* sub_0000000140563280(int nOp, Storage_140563280* pSrc, void* pDst);   // 0x0000000140563280

int sub_000000014052B460();   // 0x000000014052B460

struct Name_140563170
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140563170() : pData(nullptr), nSize(0) {}
};
struct Info_140563170
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140563170 tName;                        // 0x08

    Info_140563170(int nSignature, int nType, Name_140563170 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned long long n);
struct Value_140563170 { const char* pData; unsigned long long nSize; int Compare(const Value_140563170& o) const { unsigned long long n = o.nSize < nSize ? o.nSize : nSize; int r = n ? memcmp(pData, o.pData, n) : 0; if (!r) r = (int)nSize - (int)o.nSize; return r; } bool operator==(const Value_140563170& o) const { return Compare(o) == 0; } };
struct Storage_140563170
{
    void* pfManager;                        // 0x00
    Value_140563170* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x0000000140563170
void* sub_0000000140563170(int nOp, Storage_140563170* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140563170*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140563170 : (void*)&sub_0000000140563280;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140563170*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return *pSrc->pValue == *static_cast<Value_140563170*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        *static_cast<Info_140563170*>(pDst) = Info_140563170(sub_000000014052B460(), sub_000000014052B460(), Name_140563170());
        return nullptr;
    }
    }
    return nullptr;
}
