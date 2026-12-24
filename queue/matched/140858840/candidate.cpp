struct Storage_140858970;
void* sub_0000000140858970(int nOp, Storage_140858970* pSrc, void* pDst);   // 0x0000000140858970

int sub_0000000140562010();   // 0x0000000140562010
extern int g_0000000141E7D6F4;   // 0x0000000141E7D6F4
inline int TypeIndex_140858840()
{
    static int s_nId = g_0000000141E7D6F4++;
    return s_nId;
}

struct Name_140858840
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140858840() : pData(nullptr), nSize(0) {}
};
struct Info_140858840
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140858840 tName;                        // 0x08

    Info_140858840(int nSignature, int nType, Name_140858840 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
typedef unsigned long long Value_140858840;
struct Storage_140858840
{
    void* pfManager;                        // 0x00
    Value_140858840* pValue;                     // 0x08
};

// The manager of a value held by reference: copies the reference (0, 1), compares the value (3), hands out the
// pointer (4, 5), installs a manager with the reference (6, 7) and describes the type (8).
// 0x0000000140858840
void* sub_0000000140858840(int nOp, Storage_140858840* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 6:
    case 7:
        static_cast<Storage_140858840*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140858840 : (void*)&sub_0000000140858970;
        // fall through
    case 0:
    case 1:
        static_cast<Storage_140858840*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 3:
        return pSrc->pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {
        int nType = TypeIndex_140858840();
        *static_cast<Info_140858840*>(pDst) = Info_140858840(sub_0000000140562010(), nType, Name_140858840());
        return nullptr;
    }
    }
    return nullptr;
}
