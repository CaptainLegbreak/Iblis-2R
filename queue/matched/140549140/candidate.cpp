struct Storage_1405497F0;
void* sub_00000001405497F0(int nOp, Storage_1405497F0* pSrc, void* pDst);   // 0x00000001405497F0
struct Storage_1405498D0;
void* sub_00000001405498D0(int nOp, Storage_1405498D0* pSrc, void* pDst);   // 0x00000001405498D0

int sub_0000000140548360();   // 0x0000000140548360

struct Name_140549140
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140549140() : pData(nullptr), nSize(0) {}
};
struct Info_140549140
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140549140 tName;                         // 0x08

    Info_140549140(int nSignature, int nType, Name_140549140 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_140549140
{
    void* pfManager;                        // 0x00
    union
    {
        bool bValue;                            // 0x08
        void* pFunctor;                     // 0x08
    };
};

// The manager of a type-erased bool stored in place: copies the value (0, 1), compares (3), hands out
// its address (4, 5), makes a reference to it (6, 7) and describes the type (8).
struct MetaAny_140548580;

// 0x0000000140549140
void* sub_0000000140549140(int nOp, const MetaAny_140548580* pAny, void* pDst)
{
    Storage_140549140* pSrc = (Storage_140549140*)pAny;
    bool* pValue = &pSrc->bValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_140549140*>(pDst)->bValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const bool*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_140549140*>(pDst)->pFunctor = pValue;
        static_cast<Storage_140549140*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405497F0 : (void*)&sub_00000001405498D0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_140549140*>(pDst) = Info_140549140(sub_0000000140548360(), sub_0000000140548360(), Name_140549140());
        return nullptr;
    }
    }
    return nullptr;
}

