// iblis: std:c++17
struct Object_140578D40;
Object_140578D40* sub_0000000140578D40();   // 0x0000000140578D40
struct Object_1405797E0;
Object_1405797E0* sub_00000001405797E0();   // 0x00000001405797E0
struct MetaAny_140548580;
struct MetaHandle_1405881F0;
bool sub_00000001405881F0(MetaHandle_1405881F0 tInstance, MetaAny_140548580 tValue);   // 0x00000001405881F0
void sub_0000000140588340();   // 0x0000000140588340

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct DataNode_1405524E0
{
    unsigned int nId;                       // 0x00
    Object_140578D40* pParent;                          // 0x08
    DataNode_1405524E0* pNext;                   // 0x10
    void* pProp;                            // 0x18
    bool bStatic;                           // 0x20
    void* pfnType;                          // 0x28
    void* pfnSet;                           // 0x30
    void* pfnGet;                           // 0x38

    DataNode_1405524E0(Object_140578D40* pParentIn, void* pfnTypeIn, void* pfnSetIn, void* pfnGetIn)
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

struct Factory_1405524E0
{
    void** ppProp;                          // 0x00
};

// EnTT meta_factory::data: the member's static data node, built once (id 0, parent type, the type/set/get
// functions), then on every call given the id and pushed onto the parent type's data list; returns a factory on
// the node's property list.
// 0x00000001405524E0
Factory_1405524E0* sub_00000001405524E0(void* pThis, Factory_1405524E0* pResult, unsigned int nId)
{
    Object_140578D40* pType = sub_0000000140578D40();
    static DataNode_1405524E0 s_tNode(pType, (void*)&sub_00000001405797E0, (void*)&sub_00000001405881F0, (void*)&sub_0000000140588340);
    s_tNode.nId = nId;
    s_tNode.pNext = *(DataNode_1405524E0**)((char*)pType + 0x80);
    *(DataNode_1405524E0**)((char*)pType + 0x80) = &s_tNode;
    pResult->ppProp = &s_tNode.pProp;
    return pResult;
}


