// iblis: std:c++17
struct Object_1408890D0;
Object_1408890D0* sub_00000001408890D0();   // 0x00000001408890D0
struct Object_1405452E0;
Object_1405452E0* sub_00000001405452E0();   // 0x00000001405452E0
struct MetaAny_140548580;
struct MetaHandle_1408ABBE0;
bool sub_00000001408ABBE0(MetaHandle_1408ABBE0 tInstance, MetaAny_140548580 tValue);   // 0x00000001408ABBE0
struct MetaHandle_1408ABD20;
MetaAny_140548580 sub_00000001408ABD20(MetaHandle_1408ABD20 tInstance);   // 0x00000001408ABD20

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct DataNode_14086F090
{
    unsigned int nId;                       // 0x00
    Object_1408890D0* pParent;                          // 0x08
    DataNode_14086F090* pNext;                   // 0x10
    void* pProp;                            // 0x18
    bool bStatic;                           // 0x20
    void* pfnType;                          // 0x28
    void* pfnSet;                           // 0x30
    void* pfnGet;                           // 0x38

    DataNode_14086F090(Object_1408890D0* pParentIn, void* pfnTypeIn, void* pfnSetIn, void* pfnGetIn)
    {
        _ReadWriteBarrier();
        nId = 0;
        pfnType = pfnTypeIn;
        pParent = pParentIn;
        pfnSet = pfnSetIn;
        pNext = nullptr;
        pProp = nullptr;
        pfnGet = pfnGetIn;
        bStatic = false;
    }
};

struct Factory_14086F090
{
    void** ppProp;                          // 0x00
};

// EnTT meta_factory::data: the member's static data node, built once (id 0, parent type, the type/set/get
// functions), then on every call given the id and pushed onto the parent type's data list; returns a factory on
// the node's property list.
// 0x000000014086F090
Factory_14086F090* sub_000000014086F090(void* pThis, Factory_14086F090* pResult, unsigned int nId)
{
    Object_1408890D0* pType = sub_00000001408890D0();
    static DataNode_14086F090 s_tNode(pType, (void*)&sub_00000001405452E0, (void*)&sub_00000001408ABBE0, (void*)&sub_00000001408ABD20);
    s_tNode.nId = nId;
    s_tNode.pNext = *(DataNode_14086F090**)((char*)pType + 0x80);
    *(DataNode_14086F090**)((char*)pType + 0x80) = &s_tNode;
    pResult->ppProp = &s_tNode.pProp;
    return pResult;
}


