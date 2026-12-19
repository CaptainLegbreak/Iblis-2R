// The manager of a type-erased pointer value: copies the payload (0, 1), compares the pointer (3), hands out the
// pointer (5), installs the manager with the payload (6, 7) and describes the type (8: its index from the shared
// counter, taken once, its id and an empty name).
extern int g_0000000141F6C978;   // 0x0000000141F6C978
int sub_00000001405D0B60();   // 0x00000001405D0B60

struct StringView_14083C1D0
{
    const char* szData;
    unsigned long long nLength;

    StringView_14083C1D0() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_14083C1D0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14083C1D0 tName;     // 0x08

    TypeInfo_14083C1D0(unsigned int nIndexIn, unsigned int nIdIn, StringView_14083C1D0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

__forceinline TypeInfo_14083C1D0 GetTypeInfo_14083C1D0()
{
    static int s_nIndex = g_0000000141F6C978++;
    const unsigned int nIndex = s_nIndex;
    const unsigned int nId = sub_00000001405D0B60();
    return TypeInfo_14083C1D0(nIndex, nId, StringView_14083C1D0());
}

struct Storage_14083C1D0
{
    void* pfManager;                        // 0x00
    void* pFunctor;                         // 0x08
};

// 0x000000014083C1D0
void* sub_000000014083C1D0(int nOp, Storage_14083C1D0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_14083C1D0*>(pDst)->pfManager = (void*)&sub_000000014083C1D0;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_14083C1D0*>(pDst)->pFunctor = pSrc->pFunctor;
        return nullptr;
    case 3:
        return pSrc->pFunctor == pDst ? pDst : nullptr;
    case 5:
        return pSrc->pFunctor;
    case 8:
        *static_cast<TypeInfo_14083C1D0*>(pDst) = GetTypeInfo_14083C1D0();
        return nullptr;
    }
    return nullptr;
}
