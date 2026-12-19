// Casts a type-erased value to one type: when the value's type is that type itself (checked again through the
// manager's description), the manager hands out the pointer; otherwise the type's conversion link found under the
// value's type converts the pointer the manager hands out. Returns null for an empty value or no conversion.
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
    char aUnk08[0x60];                          // 0x08
    Link_140548C50* pChildren;                  // 0x68
};

Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

struct Span_1408B9D40
{
    void* pFirst;
    unsigned long long nSecond;
};

struct TypeInfo_1408B9D40
{
    int nIndex;                                 // 0x00
    int nId;                                    // 0x04
    Span_1408B9D40 tName;                       // 0x08
};

struct Descriptor_140889E90;
Descriptor_140889E90* sub_0000000140889E90();   // 0x0000000140889E90
int sub_00000001408B5460();   // 0x00000001408B5460

struct Value_1408B9D40;
typedef void* (*Manager_1408B9D40)(int nOp, Value_1408B9D40* pValue, void* pArg);

struct Value_1408B9D40
{
    Manager_1408B9D40 pfnManager;               // 0x00
    void* pStorage[3];                          // 0x08
    Info_140548C50* pInfo;                      // 0x20
};

// 0x00000001408B9D40
void* sub_00000001408B9D40(Value_1408B9D40* pValue)
{
    if (!pValue->pInfo)
        return nullptr;
    const TypeInfo_1408B9D40* pType = reinterpret_cast<TypeInfo_1408B9D40*>(sub_0000000140889E90());
    TypeInfo_1408B9D40 tTarget = *pType;
    if (pValue->pInfo->nId == pType->nId)
    {
        void* pResult = nullptr;
        TypeInfo_1408B9D40 tHeld = {};
        pValue->pfnManager(8, pValue, &tHeld);
        int nIndex = sub_00000001408B5460();
        int nId = sub_00000001408B5460();
        (void)nIndex;
        if (tHeld.nId == nId)
            pResult = pValue->pfnManager(4, pValue, nullptr);
        return pResult;
    }
    Link_140548C50* pLink = sub_0000000140548C50(reinterpret_cast<Info_140548C50*>(&tTarget), pValue->pInfo);
    if (!pLink)
        return nullptr;
    void* (*pfnConvert)(void*) = pLink->pfnConvert;
    return pfnConvert(pValue->pfnManager(4, pValue, nullptr));
}
