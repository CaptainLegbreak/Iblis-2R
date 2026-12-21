// iblis: std:c++17
struct Object_140578B20;
Object_140578B20* sub_0000000140578B20();   // 0x0000000140578B20
struct Object_1405793A0;
Object_1405793A0* sub_00000001405793A0();   // 0x00000001405793A0
struct MetaAny_1405A4870;
struct MetaHandle_140545A50;
bool sub_0000000140588B40(MetaHandle_140545A50 tInstance, MetaAny_1405A4870 tValue);   // 0x0000000140588B40
void sub_0000000140588C80();   // 0x0000000140588C80

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct DataNode_140552CB0
{
    unsigned int nId;                       // 0x00
    Object_140578B20* pParent;                          // 0x08
    DataNode_140552CB0* pNext;                   // 0x10
    void* pProp;                            // 0x18
    bool bStatic;                           // 0x20
    void* pfnType;                          // 0x28
    void* pfnSet;                           // 0x30
    void* pfnGet;                           // 0x38

    DataNode_140552CB0(Object_140578B20* pParentIn, void* pfnTypeIn, void* pfnSetIn, void* pfnGetIn)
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

struct Factory_140552CB0
{
    void** ppProp;                          // 0x00
};

// EnTT meta_factory::data: the member's static data node, built once (id 0, parent type, the type/set/get
// functions), then on every call given the id and pushed onto the parent type's data list; returns a factory on
// the node's property list.
// 0x0000000140552CB0
Factory_140552CB0* sub_0000000140552CB0(void* pThis, Factory_140552CB0* pResult, unsigned int nId)
{
    Object_140578B20* pType = sub_0000000140578B20();
    static DataNode_140552CB0 s_tNode(pType, (void*)&sub_00000001405793A0, (void*)&sub_0000000140588B40, (void*)&sub_0000000140588C80);
    s_tNode.nId = nId;
    s_tNode.pNext = *(DataNode_140552CB0**)((char*)pType + 0x80);
    *(DataNode_140552CB0**)((char*)pType + 0x80) = &s_tNode;
    pResult->ppProp = &s_tNode.pProp;
    return pResult;
}


