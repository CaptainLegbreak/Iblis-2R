struct Info_1405EDE80;

struct Link_1405EDE80
{
    void* pUnk00;                               // 0x00
    Link_1405EDE80* pNext;                      // 0x08
    Info_1405EDE80* (*pfnGetInfo)();            // 0x10
};

struct Info_1405EDE80
{
    int nUnk00;                                 // 0x00
    int nId;                                    // 0x04
    char aUnk08[0x60];                          // 0x08
    Link_1405EDE80* pChildren;                  // 0x68
};


int sub_00000001408F4350();   // 0x00000001408F44D0

struct Name_1408C9B90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C9B90() : pData(nullptr), nSize(0) {}
};

struct Info_1408C9B90
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C9B90 tName;                   // 0x08

    Info_1408C9B90(int nType, int nSignature, Name_1408C9B90 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};

__forceinline Info_1408C9B90 GetInfo_1408C9B90()
{
    const int nType = sub_00000001408F4350();
    const int nSignature = sub_00000001408F4350();
    return Info_1408C9B90(nType, nSignature, Name_1408C9B90());
}

Link_1405EDE80* sub_00000001405EDE80(Info_1408C9B90 tTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80
// iblis: differs the target type info is passed by value, which the ABI passes as a pointer to a copy

struct TypeDesc_1408E7130
{
    Info_1408C9B90 tInfo;                   // 0x00
};

const TypeDesc_1408E7130* sub_00000001408E7130();   // 0x00000001408E7130

// A base-class link: the cast at 0x18 turns a pointer to the derived object into one to this base.
struct Link_1408F5B70
{
    void* pUnk00;                               // 0x00
    Link_1408F5B70* pNext;                      // 0x08
    Info_1405EDE80* (*pfnGetInfo)();            // 0x10
    void* (*pfnCast)(void* pObject);            // 0x18
};

// What a manager writes for operation 8.
struct Name_1408F5B70
{
    const char* szData;
    unsigned long long nLength;
};

struct Described_1408F5B70
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    Name_1408F5B70 tName;           // 0x08
};

// A type-erased value: its manager answers operations by number (5 hands out the stored pointer, 8 describes
// the stored type), and pType is the reflected type of the value.
struct Any_1408F5B70
{
    void* (*pfManager)(int nOp, Any_1408F5B70* pSelf, void* pDst);  // 0x00
    unsigned char aStorage[0x18];                                   // 0x08
    Info_1405EDE80* pType;                                          // 0x20
};

// Gives the stored value as the type sub_1408E7130 describes: directly when the stored type is that type and
// its signature matches, through the base-class cast when that type is one of its bases, else null.
// 0x00000001408F5B70
void* sub_00000001408F5B70(Any_1408F5B70* pAny)
{
    if (!pAny->pType)
        return nullptr;
    Info_1408C9B90 tType = sub_00000001408E7130()->tInfo;
    if (pAny->pType->nId == tType.nSignatureId)
    {
        void* pResult = nullptr;
        Described_1408F5B70 tStored;
        tStored.nIndex = 0;
        tStored.nId = 0;
        tStored.tName = {};
        pAny->pfManager(8, pAny, &tStored);
        if (tStored.nId == GetInfo_1408C9B90().nSignatureId)
        {
            auto pfManager = pAny->pfManager;
            pResult = pfManager(5, pAny, nullptr);
        }
        return pResult;
    }
    Link_1408F5B70* pLink = (Link_1408F5B70*)sub_00000001405EDE80(tType, pAny->pType);
    if (!pLink)
        return nullptr;
    auto pfnCast = pLink->pfnCast;
    auto pfManager = pAny->pfManager;
    return pfnCast(pfManager(5, pAny, nullptr));
}
