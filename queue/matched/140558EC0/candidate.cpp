struct Storage_140563CB0;
void* sub_0000000140563CB0(int nOp, Storage_140563CB0* pSrc, void* pDst);   // 0x0000000140563CB0
struct Storage_140563D90;
void* sub_0000000140563D90(int nOp, Storage_140563D90* pSrc, void* pDst);   // 0x0000000140563D90

int sub_00000001404DC850();   // 0x00000001404DC850

struct Name_140558EC0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140558EC0() : pData(nullptr), nSize(0) {}
};
struct Info_140558EC0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140558EC0 tName;                         // 0x08

    Info_140558EC0(int nSignature, int nType, Name_140558EC0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A float wrapped in a struct (no comparison of its own).
struct FloatValue_140558EC0
{
    float fValue;
};

// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_140558EC0
{
    void* pfManager;                        // 0x00
    union
    {
        FloatValue_140558EC0 tValue;                            // 0x08
        void* pFunctor;                     // 0x08
    };
};

// The manager of a type-erased FloatValue_140558EC0 stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
// 0x0000000140558EC0
void* sub_0000000140558EC0(int nOp, Storage_140558EC0* pSrc, void* pDst)
{
    FloatValue_140558EC0* pValue = &pSrc->tValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_140558EC0*>(pDst)->tValue = *pValue;
        return nullptr;
    case 3:
        return pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_140558EC0*>(pDst)->pFunctor = pValue;
        static_cast<Storage_140558EC0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140563CB0 : (void*)&sub_0000000140563D90;
        return nullptr;
    case 8:
    {
        *static_cast<Info_140558EC0*>(pDst) = Info_140558EC0(sub_00000001404DC850(), sub_00000001404DC850(), Name_140558EC0());
        return nullptr;
    }
    }
    return nullptr;
}

