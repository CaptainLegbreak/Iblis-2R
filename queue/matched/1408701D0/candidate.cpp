// iblis: std:c++17
struct Object_140888EB0;
Object_140888EB0* sub_0000000140888EB0();   // 0x0000000140888EB0
struct Object_1405451D0;
Object_1405451D0* sub_00000001405451D0();   // 0x00000001405451D0
struct MetaAny_140548580;
struct MetaHandle_1408ADED0;
bool sub_00000001408ADED0(MetaHandle_1408ADED0 tInstance, MetaAny_140548580 tValue);   // 0x00000001408ADED0
void sub_00000001408AE010();   // 0x00000001408AE010

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct DataNode_1408701D0
{
    unsigned int nId;                       // 0x00
    Object_140888EB0* pParent;                          // 0x08
    DataNode_1408701D0* pNext;                   // 0x10
    void* pProp;                            // 0x18
    bool bStatic;                           // 0x20
    void* pfnType;                          // 0x28
    void* pfnSet;                           // 0x30
    void* pfnGet;                           // 0x38

    DataNode_1408701D0(Object_140888EB0* pParentIn, void* pfnTypeIn, void* pfnSetIn, void* pfnGetIn)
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

struct Factory_1408701D0
{
    void** ppProp;                          // 0x00
};

// EnTT meta_factory::data: the member's static data node, built once (id 0, parent type, the type/set/get
// functions), then on every call given the id and pushed onto the parent type's data list; returns a factory on
// the node's property list.
// 0x00000001408701D0
Factory_1408701D0* sub_00000001408701D0(void* pThis, Factory_1408701D0* pResult, unsigned int nId)
{
    Object_140888EB0* pType = sub_0000000140888EB0();
    static DataNode_1408701D0 s_tNode(pType, (void*)&sub_00000001405451D0, (void*)&sub_00000001408ADED0, (void*)&sub_00000001408AE010);
    s_tNode.nId = nId;
    s_tNode.pNext = *(DataNode_1408701D0**)((char*)pType + 0x80);
    *(DataNode_1408701D0**)((char*)pType + 0x80) = &s_tNode;
    pResult->ppProp = &s_tNode.pProp;
    return pResult;
}


