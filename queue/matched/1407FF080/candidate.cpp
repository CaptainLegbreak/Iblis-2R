// iblis: std:c++17
struct Object_140817B10;
Object_140817B10* sub_0000000140817B10();   // 0x0000000140817B10
struct Object_1405BA750;
Object_1405BA750* sub_00000001405BA750();   // 0x00000001405BA750
struct MetaAny_1404D9D30;
struct MetaHandle_14083CDC0;
bool sub_000000014083CDC0(MetaHandle_14083CDC0 tInstance, MetaAny_1404D9D30 tValue);   // 0x000000014083CDC0
void sub_000000014083CF00();   // 0x000000014083CF00

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct DataNode_1407FF080
{
    unsigned int nId;                       // 0x00
    Object_140817B10* pParent;                          // 0x08
    DataNode_1407FF080* pNext;                   // 0x10
    void* pProp;                            // 0x18
    bool bStatic;                           // 0x20
    void* pfnType;                          // 0x28
    void* pfnSet;                           // 0x30
    void* pfnGet;                           // 0x38

    DataNode_1407FF080(Object_140817B10* pParentIn, void* pfnTypeIn, void* pfnSetIn, void* pfnGetIn)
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

struct Factory_1407FF080
{
    void** ppProp;                          // 0x00
};

// EnTT meta_factory::data: the member's static data node, built once (id 0, parent type, the type/set/get
// functions), then on every call given the id and pushed onto the parent type's data list; returns a factory on
// the node's property list.
// 0x00000001407FF080
Factory_1407FF080* sub_00000001407FF080(void* pThis, Factory_1407FF080* pResult, unsigned int nId)
{
    Object_140817B10* pType = sub_0000000140817B10();
    static DataNode_1407FF080 s_tNode(pType, (void*)&sub_00000001405BA750, (void*)&sub_000000014083CDC0, (void*)&sub_000000014083CF00);
    s_tNode.nId = nId;
    s_tNode.pNext = *(DataNode_1407FF080**)((char*)pType + 0x80);
    *(DataNode_1407FF080**)((char*)pType + 0x80) = &s_tNode;
    pResult->ppProp = &s_tNode.pProp;
    return pResult;
}


