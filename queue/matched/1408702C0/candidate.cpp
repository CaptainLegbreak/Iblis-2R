// iblis: std:c++17
struct Object_140888EB0;
Object_140888EB0* sub_0000000140888EB0();   // 0x0000000140888EB0
struct Object_14062A0C0;
Object_14062A0C0* sub_000000014062A0C0();   // 0x000000014062A0C0
struct MetaAny_140548580;
struct MetaHandle_1408AE1C0;
bool sub_00000001408AE1C0(MetaHandle_1408AE1C0 tInstance, MetaAny_140548580 tValue);   // 0x00000001408AE1C0
void sub_00000001408AE300();   // 0x00000001408AE300

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct DataNode_1408702C0
{
    unsigned int nId;                       // 0x00
    Object_140888EB0* pParent;                          // 0x08
    DataNode_1408702C0* pNext;                   // 0x10
    void* pProp;                            // 0x18
    bool bStatic;                           // 0x20
    void* pfnType;                          // 0x28
    void* pfnSet;                           // 0x30
    void* pfnGet;                           // 0x38

    DataNode_1408702C0(Object_140888EB0* pParentIn, void* pfnTypeIn, void* pfnSetIn, void* pfnGetIn)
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

struct Factory_1408702C0
{
    void** ppProp;                          // 0x00
};

// EnTT meta_factory::data: the member's static data node, built once (id 0, parent type, the type/set/get
// functions), then on every call given the id and pushed onto the parent type's data list; returns a factory on
// the node's property list.
// 0x00000001408702C0
Factory_1408702C0* sub_00000001408702C0(void* pThis, Factory_1408702C0* pResult, unsigned int nId)
{
    Object_140888EB0* pType = sub_0000000140888EB0();
    static DataNode_1408702C0 s_tNode(pType, (void*)&sub_000000014062A0C0, (void*)&sub_00000001408AE1C0, (void*)&sub_00000001408AE300);
    s_tNode.nId = nId;
    s_tNode.pNext = *(DataNode_1408702C0**)((char*)pType + 0x80);
    *(DataNode_1408702C0**)((char*)pType + 0x80) = &s_tNode;
    pResult->ppProp = &s_tNode.pProp;
    return pResult;
}


