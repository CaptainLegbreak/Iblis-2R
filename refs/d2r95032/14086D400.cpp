// iblis: std:c++17
struct Object_1408891E0;
Object_1408891E0* sub_00000001408891E0();   // 0x00000001408891E0
struct Object_1405452E0;
Object_1405452E0* sub_00000001405452E0();   // 0x00000001405452E0
struct MetaAny_140548580;
struct MetaHandle_1408A6C60;
bool sub_00000001408A6C60(MetaHandle_1408A6C60 tInstance, MetaAny_140548580 tValue);   // 0x00000001408A6C60
struct MetaHandle_1408A6DA0;
MetaAny_140548580 sub_00000001408A6DA0(MetaHandle_1408A6DA0 tInstance);   // 0x00000001408A6DA0

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct DataNode_14086D400
{
    unsigned int nId;                       // 0x00
    Object_1408891E0* pParent;                          // 0x08
    DataNode_14086D400* pNext;                   // 0x10
    void* pProp;                            // 0x18
    bool bStatic;                           // 0x20
    void* pfnType;                          // 0x28
    void* pfnSet;                           // 0x30
    void* pfnGet;                           // 0x38

    DataNode_14086D400(Object_1408891E0* pParentIn, void* pfnTypeIn, void* pfnSetIn, void* pfnGetIn)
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

struct Factory_14086D400
{
    void** ppProp;                          // 0x00
};

// EnTT meta_factory::data: the member's static data node, built once (id 0, parent type, the type/set/get
// functions), then on every call given the id and pushed onto the parent type's data list; returns a factory on
// the node's property list.
// 0x000000014086D400
Factory_14086D400* sub_000000014086D400(void* pThis, Factory_14086D400* pResult, unsigned int nId)
{
    Object_1408891E0* pType = sub_00000001408891E0();
    static DataNode_14086D400 s_tNode(pType, (void*)&sub_00000001405452E0, (void*)&sub_00000001408A6C60, (void*)&sub_00000001408A6DA0);
    s_tNode.nId = nId;
    s_tNode.pNext = *(DataNode_14086D400**)((char*)pType + 0x80);
    *(DataNode_14086D400**)((char*)pType + 0x80) = &s_tNode;
    pResult->ppProp = &s_tNode.pProp;
    return pResult;
}


