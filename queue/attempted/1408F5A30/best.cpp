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


int sub_00000001408F44D0();   // 0x00000001408F44D0

struct StringView_1408E6CF0
{
    const char* szData;
    unsigned long long nLength;

    StringView_1408E6CF0() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1408E6CF0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408E6CF0 tName;     // 0x08

    TypeInfo_1408E6CF0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408E6CF0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

__forceinline TypeInfo_1408E6CF0 GetTypeInfo_1408E6CF0()
{
    const unsigned int nIndex = sub_00000001408F44D0();
    const unsigned int nId = sub_00000001408F44D0();
    return TypeInfo_1408E6CF0(nIndex, nId, StringView_1408E6CF0());
}

Link_1405EDE80* sub_00000001405EDE80(TypeInfo_1408E6CF0 tTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80
// iblis: differs the target type info is passed by value, which the ABI passes as a pointer to a copy

struct Object_1408E6CF0
{
    TypeInfo_1408E6CF0 typeInfo;            // 0x00
};

Object_1408E6CF0* sub_00000001408E6CF0();   // 0x00000001408E6CF0

// A base-class link: the cast at 0x18 turns a pointer to the derived object into one to this base.
struct Link_1408F5A30
{
    void* pUnk00;                               // 0x00
    Link_1408F5A30* pNext;                      // 0x08
    Info_1405EDE80* (*pfnGetInfo)();            // 0x10
    void* (*pfnCast)(void* pObject);            // 0x18
};

// What a manager writes for operation 8.
struct Name_1408F5A30
{
    const char* szData;
    unsigned long long nLength;
};

struct Described_1408F5A30
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    Name_1408F5A30 tName;           // 0x08
};

// A type-erased value: its manager answers operations by number (5 hands out the stored pointer, 8 describes
// the stored type), and pType is the reflected type of the value.
struct Any_1408F5A30
{
    void* (*pfManager)(int nOp, Any_1408F5A30* pSelf, void* pDst);  // 0x00
    unsigned char aStorage[0x18];                                   // 0x08
    Info_1405EDE80* pType;                                          // 0x20
};

// Gives the stored value as the type sub_1408E6CF0 describes: directly when the stored type is that type and
// its signature matches, through the base-class cast when that type is one of its bases, else null.
// 0x00000001408F5A30
void* sub_00000001408F5A30(Any_1408F5A30* pAny)
{
    if (!pAny->pType)
        return nullptr;
    TypeInfo_1408E6CF0 tType = sub_00000001408E6CF0()->typeInfo;
    if (pAny->pType->nId == tType.nId)
    {
        void* pResult = nullptr;
        Described_1408F5A30 tStored;
        tStored.nIndex = 0;
        tStored.nId = 0;
        tStored.tName = {};
        pAny->pfManager(8, pAny, &tStored);
        if (tStored.nId == GetTypeInfo_1408E6CF0().nId)
        {
            auto pfManager = pAny->pfManager;
            pResult = pfManager(5, pAny, nullptr);
        }
        return pResult;
    }
    Link_1408F5A30* pLink = (Link_1408F5A30*)sub_00000001405EDE80(tType, pAny->pType);
    if (!pLink)
        return nullptr;
    auto pfnCast = pLink->pfnCast;
    auto pfManager = pAny->pfManager;
    return pfnCast(pfManager(5, pAny, nullptr));
}
