// A checked cast through a type-erased holder: same type, or a registered base cast.

struct TypeKey_1405453F0
{
    TypeKey_1405453F0() { n08 = 0; n10 = 0; nHash = 0; nId = 0; }

    unsigned int nHash;      // 0x00
    unsigned int nId;        // 0x04
    unsigned long long n08;  // 0x08
    unsigned long long n10;  // 0x10
};

struct TypeDesc_140548680
{
    unsigned int n00;        // 0x00
    unsigned int nId;        // 0x04
};

struct CastNode_140548C50
{
    void* p00;
    void* p08;
    void* p10;
    void* (*pfnCast)(void* p);   // 0x18
};

struct Holder_140548680;
typedef void* (*HolderManager_140548680)(int nOp, Holder_140548680* pHolder, void* pArg);

struct Holder_140548680
{
    HolderManager_140548680 pfnManager;   // 0x00
    void* p08;
    void* p10;
    void* p18;
    TypeDesc_140548680* pDesc;            // 0x20
};

const TypeKey_1405453F0* sub_00000001405453F0();   // 0x00000001405453F0
int sub_00000001405482A0();                        // 0x00000001405482A0
CastNode_140548C50* sub_0000000140548C50(const TypeKey_1405453F0* pKey, TypeDesc_140548680* pDesc);   // 0x0000000140548C50

// 0x0000000140548680
void* sub_0000000140548680(Holder_140548680* pHolder)
{
    if (!pHolder->pDesc)
        return nullptr;
    TypeKey_1405453F0 key = *sub_00000001405453F0();
    if (pHolder->pDesc->nId == key.nId)
    {
        void* pResult = nullptr;
        TypeKey_1405453F0 held;
        pHolder->pfnManager(8, pHolder, &held);
        sub_00000001405482A0();
        if (held.nId == sub_00000001405482A0())
        {
            HolderManager_140548680 pfnManager = pHolder->pfnManager;
            pResult = pfnManager(5, pHolder, nullptr);
        }
        return pResult;
    }
    CastNode_140548C50* pNode;
    {
        TypeKey_1405453F0 keyCopy = key;
        pNode = sub_0000000140548C50(&keyCopy, pHolder->pDesc);
    }
    if (!pNode)
        return nullptr;
    void* (*pfnCast)(void*) = pNode->pfnCast;
    HolderManager_140548680 pfnManager = pHolder->pfnManager;
    return pfnCast(pfnManager(5, pHolder, nullptr));
}
