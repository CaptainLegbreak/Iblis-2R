// iblis: std:c++17
struct Object_14050A110;
Object_14050A110* sub_000000014050A110();   // 0x000000014050A110
struct Object_14050A990;
Object_14050A990* sub_000000014050A990();   // 0x000000014050A990
struct MetaAny_140535F40;
struct MetaHandle_1404D7200;
bool sub_000000014051A130(MetaHandle_1404D7200 tInstance, MetaAny_140535F40 tValue);   // 0x000000014051A130
void sub_000000014051A270();   // 0x000000014051A270

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct DataNode_1404E4400
{
    unsigned int nId;                       // 0x00
    Object_14050A110* pParent;                          // 0x08
    DataNode_1404E4400* pNext;                   // 0x10
    void* pProp;                            // 0x18
    bool bStatic;                           // 0x20
    void* pfnType;                          // 0x28
    void* pfnSet;                           // 0x30
    void* pfnGet;                           // 0x38

    DataNode_1404E4400(Object_14050A110* pParentIn, void* pfnTypeIn, void* pfnSetIn, void* pfnGetIn)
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

struct Factory_1404E4400
{
    void** ppProp;                          // 0x00
};

// EnTT meta_factory::data: the member's static data node, built once (id 0, parent type, the type/set/get
// functions), then on every call given the id and pushed onto the parent type's data list; returns a factory on
// the node's property list.
// 0x00000001404E4400
Factory_1404E4400* sub_00000001404E4400(void* pThis, Factory_1404E4400* pResult, unsigned int nId)
{
    Object_14050A110* pType = sub_000000014050A110();
    static DataNode_1404E4400 s_tNode(pType, (void*)&sub_000000014050A990, (void*)&sub_000000014051A130, (void*)&sub_000000014051A270);
    s_tNode.nId = nId;
    s_tNode.pNext = *(DataNode_1404E4400**)((char*)pType + 0x80);
    *(DataNode_1404E4400**)((char*)pType + 0x80) = &s_tNode;
    pResult->ppProp = &s_tNode.pProp;
    return pResult;
}


