struct Storage_1407CA0F0;
void* sub_00000001407CA0F0(int nOp, Storage_1407CA0F0* pSrc, void* pDst);   // 0x00000001407CA0F0
struct Storage_1407CA1D0;
void* sub_00000001407CA1D0(int nOp, Storage_1407CA1D0* pSrc, void* pDst);   // 0x00000001407CA1D0

int sub_00000001407C3EC0();   // 0x00000001407C3EC0

struct Name_1407C9260
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1407C9260() : pData(nullptr), nSize(0) {}
};
struct Info_1407C9260
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1407C9260 tName;                         // 0x08

    Info_1407C9260(int nSignature, int nType, Name_1407C9260 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
// A type-erased value: its manager and the value stored in place, or a pointer for a reference.
struct Storage_1407C9260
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
// 0x00000001407C9260
void* sub_00000001407C9260(int nOp, Storage_1407C9260* pSrc, void* pDst)
{
    bool* pValue = &pSrc->bValue;
    switch (nOp)
    {
    case 0:
    case 1:
        static_cast<Storage_1407C9260*>(pDst)->bValue = *pValue;
        return nullptr;
    case 3:
        return *pValue == *static_cast<const bool*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pValue;
    case 6:
    case 7:
        static_cast<Storage_1407C9260*>(pDst)->pFunctor = pValue;
        static_cast<Storage_1407C9260*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001407CA0F0 : (void*)&sub_00000001407CA1D0;
        return nullptr;
    case 8:
    {
        *static_cast<Info_1407C9260*>(pDst) = Info_1407C9260(sub_00000001407C3EC0(), sub_00000001407C3EC0(), Name_1407C9260());
        return nullptr;
    }
    }
    return nullptr;
}

