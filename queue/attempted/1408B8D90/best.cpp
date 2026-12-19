int sub_00000001408B5340();   // 0x00000001408B5340

struct Name_1408C99E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C99E0() : pData(nullptr), nSize(0) {}
};
struct Info_1408C99E0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C99E0 tName;                   // 0x08

    Info_1408C99E0() : nTypeId(0), nSignatureId(0) { tName.pData = nullptr; tName.nSize = 0; }
    Info_1408C99E0(int nSignature, int nType, Name_1408C99E0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};

// Only the head of the descriptor is read here.
struct TypeDesc_14088A4E0
{
    Info_1408C99E0 tInfo;                   // 0x00
};
const TypeDesc_14088A4E0* sub_000000014088A4E0();   // 0x000000014088A4E0

struct Info_140548C50;
struct Link_140548C50
{
    void* pUnk00;                               // 0x00
    Link_140548C50* pNext;                      // 0x08
    Info_140548C50* (*pfnGetInfo)();            // 0x10
    void* (*pfnConvert)(void* pValue);          // 0x18
};
struct Info_140548C50
{
    int nUnk00;                                 // 0x00
    int nId;                                    // 0x04
};
Link_140548C50* sub_0000000140548C50(Info_1408C99E0 tTarget, Info_140548C50* pInfo);   // 0x0000000140548C50
// iblis: differs the target info is passed by value here; a 24-byte value goes by hidden pointer, so the call is the same

struct Any_1408B8D90;
typedef void* (*Manager_1408B8D90)(int nOp, Any_1408B8D90* pAny, void* pOther);

// A type-erased value: its manager, the payload, and the stored type's info.
struct Any_1408B8D90
{
    Manager_1408B8D90 pfManager;            // 0x00
    char aPayload[0x18];                    // 0x08
    Info_140548C50* pType;                  // 0x20
};

// Casts the value to the type described by 0x14088A4E0: hands out its pointer when the stored type is that type,
// otherwise converts it through the stored type's conversion to it, if there is one.
// 0x00000001408B8D90
void* sub_00000001408B8D90(Any_1408B8D90* pAny)
{
    if (!pAny->pType)
        return 0;
    const TypeDesc_14088A4E0* pDesc = sub_000000014088A4E0();
    Info_1408C99E0 tWanted = pDesc->tInfo;
    if (pAny->pType->nId == tWanted.nSignatureId)
    {
        void* pResult = 0;
        Info_1408C99E0 tStored;
        pAny->pfManager(8, pAny, &tStored);
        if (tStored.nSignatureId == Info_1408C99E0(sub_00000001408B5340(), sub_00000001408B5340(), Name_1408C99E0()).nSignatureId)
        {
            Manager_1408B8D90 pfManager = pAny->pfManager;
            pResult = pfManager(4, pAny, 0);
        }
        return pResult;
    }
    Link_140548C50* pLink = sub_0000000140548C50(pDesc->tInfo, pAny->pType);
    if (!pLink)
        return 0;
    void* (*pfnConvert)(void*) = pLink->pfnConvert;
    Manager_1408B8D90 pfManager = pAny->pfManager;
    return pfnConvert(pfManager(4, pAny, 0));
}
