// iblis: std:c++17
struct Object_14050A330;
Object_14050A330* sub_000000014050A330();   // 0x000000014050A330
struct Object_14050ADD0;
Object_14050ADD0* sub_000000014050ADD0();   // 0x000000014050ADD0
struct MetaAny_1404D9D30;
struct MetaHandle_1405197E0;
bool sub_00000001405197E0(MetaHandle_1405197E0 tInstance, MetaAny_1404D9D30 tValue);   // 0x00000001405197E0
void sub_0000000140519930();   // 0x0000000140519930

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct DataNode_1404E3C30
{
    unsigned int nId;                       // 0x00
    Object_14050A330* pParent;                          // 0x08
    DataNode_1404E3C30* pNext;                   // 0x10
    void* pProp;                            // 0x18
    bool bStatic;                           // 0x20
    void* pfnType;                          // 0x28
    void* pfnSet;                           // 0x30
    void* pfnGet;                           // 0x38

    DataNode_1404E3C30(Object_14050A330* pParentIn, void* pfnTypeIn, void* pfnSetIn, void* pfnGetIn)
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

struct Factory_1404E3C30
{
    void** ppProp;                          // 0x00
};

// EnTT meta_factory::data: the member's static data node, built once (id 0, parent type, the type/set/get
// functions), then on every call given the id and pushed onto the parent type's data list; returns a factory on
// the node's property list.
// 0x00000001404E3C30
Factory_1404E3C30* sub_00000001404E3C30(void* pThis, Factory_1404E3C30* pResult, unsigned int nId)
{
    Object_14050A330* pType = sub_000000014050A330();
    static DataNode_1404E3C30 s_tNode(pType, (void*)&sub_000000014050ADD0, (void*)&sub_00000001405197E0, (void*)&sub_0000000140519930);
    s_tNode.nId = nId;
    s_tNode.pNext = *(DataNode_1404E3C30**)((char*)pType + 0x80);
    *(DataNode_1404E3C30**)((char*)pType + 0x80) = &s_tNode;
    pResult->ppProp = &s_tNode.pProp;
    return pResult;
}


