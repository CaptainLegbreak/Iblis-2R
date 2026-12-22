// iblis: std:c++17
#include "entt/entt.hpp"

struct Object_1408891E0;
Object_1408891E0* sub_00000001408891E0();   // 0x00000001408891E0
struct Object_14057A070;
Object_14057A070* sub_000000014057A070();   // 0x000000014057A070
void* sub_0000000140551100(long long nIndex);   // 0x0000000140551100
entt::meta_any sub_000000014086E350(entt::meta_handle instance, entt::meta_any* args);   // 0x000000014086E350

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct FuncNode_14086E210
{
    unsigned int nId;                       // 0x00
    Object_1408891E0* pParent;              // 0x08
    FuncNode_14086E210* pNext;              // 0x10
    void* pProp;                            // 0x18
    unsigned long long nSize;               // 0x20
    bool bConst;                            // 0x28
    bool bStatic;                           // 0x29
    void* pfnRet;                           // 0x30
    void* pfnArg;                           // 0x38
    void* pfnInvoke;                        // 0x40

    FuncNode_14086E210(Object_1408891E0* pParentIn, unsigned long long nSizeIn, bool bConstIn, bool bStaticIn, void* pfnRetIn, void* pfnArgIn, void* pfnInvokeIn)
    {
        _ReadWriteBarrier();
        nId = 0;
        pfnRet = pfnRetIn;
        pParent = pParentIn;
        pfnArg = pfnArgIn;
        pNext = nullptr;
        pProp = nullptr;
        pfnInvoke = pfnInvokeIn;
        nSize = nSizeIn;
        bConst = bConstIn;
        bStatic = bStaticIn;
    }
};

struct Factory_14086E210
{
    void** ppProp;                          // 0x00
};

// EnTT meta_factory::func: the function's static node, built once (id 0, parent type, four arguments, static,
// the return-type, argument and invoke functions), then given the id and linked into the parent type's function
// list after any overloads of the same id with fewer arguments; returns a factory on the node's property list.
// 0x000000014086E210
Factory_14086E210* sub_000000014086E210(void* pThis, Factory_14086E210* pResult, unsigned int nId)
{
    Object_1408891E0* pType = sub_00000001408891E0();
    static FuncNode_14086E210 s_tNode(pType, 4, false, true, (void*)&sub_000000014057A070, (void*)&sub_0000000140551100, (void*)&sub_000000014086E350);
    FuncNode_14086E210** it = (FuncNode_14086E210**)((char*)pType + 0x88);
    for (; *it && (*it)->nId != nId; it = &(*it)->pNext);
    for (; *it && (*it)->nId == nId && (*it)->nSize < s_tNode.nSize; it = &(*it)->pNext);
    s_tNode.nId = nId;
    s_tNode.pNext = *it;
    *it = &s_tNode;
    pResult->ppProp = &s_tNode.pProp;
    return pResult;
}
