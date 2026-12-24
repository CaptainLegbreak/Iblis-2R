// iblis: std:c++17
// EnTT meta_factory::func: the function's static node, built once (id 0, parent type, the return-type, argument and
// invoke functions, four arguments, static), then on every call given the id and linked into the parent type's
// function list after the overloads with the same id and fewer arguments; returns a factory on the node's
// property list.
struct Object_14050A220;
Object_14050A220* sub_000000014050A220();   // 0x000000014050A220
struct Object_14050B660;
Object_14050B660* sub_000000014050B660();   // 0x000000014050B660
void* sub_00000001404E2850(long long nIndex);   // 0x00000001404E2850
void sub_00000001404E4140();   // 0x00000001404E4140

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct FuncNode_1404E4000
{
    unsigned int nId;                       // 0x00
    Object_14050A220* pParent;              // 0x08
    FuncNode_1404E4000* pNext;              // 0x10
    void* pProp;                            // 0x18
    unsigned long long nArity;              // 0x20
    bool bConst;                            // 0x28
    bool bStatic;                           // 0x29
    void* pfnRet;                           // 0x30
    void* pfnArg;                           // 0x38
    void* pfnInvoke;                        // 0x40

    FuncNode_1404E4000(Object_14050A220* pParentIn, void* pfnRetIn, void* pfnArgIn, void* pfnInvokeIn)
    {
        _ReadWriteBarrier();
        nId = 0;
        pfnRet = pfnRetIn;
        pParent = pParentIn;
        pfnArg = pfnArgIn;
        pNext = nullptr;
        pProp = nullptr;
        pfnInvoke = pfnInvokeIn;
        nArity = 4;
        bConst = false;
        bStatic = true;
    }
};

struct Factory_1404E4000
{
    void** ppProp;                          // 0x00
};

// 0x00000001404E4000
Factory_1404E4000* sub_00000001404E4000(void* pThis, Factory_1404E4000* pResult, unsigned int nId)
{
    Object_14050A220* pType = sub_000000014050A220();
    static FuncNode_1404E4000 s_tNode(pType, (void*)&sub_000000014050B660, (void*)&sub_00000001404E2850,
        (void*)&sub_00000001404E4140);
    FuncNode_1404E4000** ppIt = (FuncNode_1404E4000**)((char*)pType + 0x88);
    for (; *ppIt && (*ppIt)->nId != nId; ppIt = &(*ppIt)->pNext)
        ;
    for (; *ppIt && (*ppIt)->nId == nId && (*ppIt)->nArity < s_tNode.nArity; ppIt = &(*ppIt)->pNext)
        ;
    s_tNode.nId = nId;
    s_tNode.pNext = *ppIt;
    *ppIt = &s_tNode;
    pResult->ppProp = &s_tNode.pProp;
    return pResult;
}
