// iblis: std:c++17
struct Object_14050A110;
Object_14050A110* sub_000000014050A110();   // 0x000000014050A110
struct Object_1404D6A90;
Object_1404D6A90* sub_00000001404D6A90();   // 0x00000001404D6A90
struct MetaAny_1404D9D30;
struct MetaHandle_14051A420;
bool sub_000000014051A420(MetaHandle_14051A420 tInstance, MetaAny_1404D9D30 tValue);   // 0x000000014051A420
void sub_000000014051A560();   // 0x000000014051A560

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct DataNode_1404E44F0
{
    unsigned int nId;                       // 0x00
    Object_14050A110* pParent;                          // 0x08
    DataNode_1404E44F0* pNext;                   // 0x10
    void* pProp;                            // 0x18
    bool bStatic;                           // 0x20
    void* pfnType;                          // 0x28
    void* pfnSet;                           // 0x30
    void* pfnGet;                           // 0x38

    DataNode_1404E44F0(Object_14050A110* pParentIn, void* pfnTypeIn, void* pfnSetIn, void* pfnGetIn)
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

struct Factory_1404E44F0
{
    void** ppProp;                          // 0x00
};

// EnTT meta_factory::data: the member's static data node, built once (id 0, parent type, the type/set/get
// functions), then on every call given the id and pushed onto the parent type's data list; returns a factory on
// the node's property list.
// 0x00000001404E44F0
Factory_1404E44F0* sub_00000001404E44F0(void* pThis, Factory_1404E44F0* pResult, unsigned int nId)
{
    Object_14050A110* pType = sub_000000014050A110();
    static DataNode_1404E44F0 s_tNode(pType, (void*)&sub_00000001404D6A90, (void*)&sub_000000014051A420, (void*)&sub_000000014051A560);
    s_tNode.nId = nId;
    s_tNode.pNext = *(DataNode_1404E44F0**)((char*)pType + 0x80);
    *(DataNode_1404E44F0**)((char*)pType + 0x80) = &s_tNode;
    pResult->ppProp = &s_tNode.pProp;
    return pResult;
}


