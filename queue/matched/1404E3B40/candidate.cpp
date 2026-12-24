// iblis: std:c++17
struct Object_14050A330;
Object_14050A330* sub_000000014050A330();   // 0x000000014050A330
struct Object_14050AEE0;
Object_14050AEE0* sub_000000014050AEE0();   // 0x000000014050AEE0
void sub_0000000140519440();   // 0x0000000140519440
void sub_00000001405195E0();   // 0x00000001405195E0

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct DataNode_1404E3B40
{
    unsigned int nId;                       // 0x00
    Object_14050A330* pParent;                          // 0x08
    DataNode_1404E3B40* pNext;                   // 0x10
    void* pProp;                            // 0x18
    bool bStatic;                           // 0x20
    void* pfnType;                          // 0x28
    void* pfnSet;                           // 0x30
    void* pfnGet;                           // 0x38

    DataNode_1404E3B40(Object_14050A330* pParentIn, void* pfnTypeIn, void* pfnSetIn, void* pfnGetIn)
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

struct Factory_1404E3B40
{
    void** ppProp;                          // 0x00
};

// EnTT meta_factory::data: the member's static data node, built once (id 0, parent type, the type/set/get
// functions), then on every call given the id and pushed onto the parent type's data list; returns a factory on
// the node's property list.
// 0x00000001404E3B40
Factory_1404E3B40* sub_00000001404E3B40(void* pThis, Factory_1404E3B40* pResult, unsigned int nId)
{
    Object_14050A330* pType = sub_000000014050A330();
    static DataNode_1404E3B40 s_tNode(pType, (void*)&sub_000000014050AEE0, (void*)&sub_0000000140519440, (void*)&sub_00000001405195E0);
    s_tNode.nId = nId;
    s_tNode.pNext = *(DataNode_1404E3B40**)((char*)pType + 0x80);
    *(DataNode_1404E3B40**)((char*)pType + 0x80) = &s_tNode;
    pResult->ppProp = &s_tNode.pProp;
    return pResult;
}


