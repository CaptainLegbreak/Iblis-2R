// iblis: std:c++17
struct Object_140817B10;
Object_140817B10* sub_0000000140817B10();   // 0x0000000140817B10
struct Object_14050A990;
Object_14050A990* sub_000000014050A990();   // 0x000000014050A990
struct MetaAny_140535F40;
struct MetaHandle_1404D7200;
bool sub_000000014083C7E0(MetaHandle_1404D7200 tInstance, MetaAny_140535F40 tValue);   // 0x000000014083C7E0
struct MetaAny_1404D9D30;
struct MetaHandle_14083C920;
MetaAny_1404D9D30 sub_000000014083C920(MetaHandle_14083C920 tInstance);   // 0x000000014083C920

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct DataNode_1407FEEA0
{
    unsigned int nId;                       // 0x00
    Object_140817B10* pParent;                          // 0x08
    DataNode_1407FEEA0* pNext;                   // 0x10
    void* pProp;                            // 0x18
    bool bStatic;                           // 0x20
    void* pfnType;                          // 0x28
    void* pfnSet;                           // 0x30
    void* pfnGet;                           // 0x38

    DataNode_1407FEEA0(Object_140817B10* pParentIn, void* pfnTypeIn, void* pfnSetIn, void* pfnGetIn)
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

struct Factory_1407FEEA0
{
    void** ppProp;                          // 0x00
};

// EnTT meta_factory::data: the member's static data node, built once (id 0, parent type, the type/set/get
// functions), then on every call given the id and pushed onto the parent type's data list; returns a factory on
// the node's property list.
// 0x00000001407FEEA0
Factory_1407FEEA0* sub_00000001407FEEA0(void* pThis, Factory_1407FEEA0* pResult, unsigned int nId)
{
    Object_140817B10* pType = sub_0000000140817B10();
    static DataNode_1407FEEA0 s_tNode(pType, (void*)&sub_000000014050A990, (void*)&sub_000000014083C7E0, (void*)&sub_000000014083C920);
    s_tNode.nId = nId;
    s_tNode.pNext = *(DataNode_1407FEEA0**)((char*)pType + 0x80);
    *(DataNode_1407FEEA0**)((char*)pType + 0x80) = &s_tNode;
    pResult->ppProp = &s_tNode.pProp;
    return pResult;
}


