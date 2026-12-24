// iblis: std:c++17
// EnTT meta_factory::func: the function's static node, built once (id 0, parent type, the return-type, argument and
// invoke functions, four arguments, static), then on every call given the id and linked into the parent type's
// function list after the overloads with the same id and fewer arguments; returns a factory on the node's
// property list.
struct Object_140817B10;
Object_140817B10* sub_0000000140817B10();   // 0x0000000140817B10
void* sub_00000001404E2850(long long nIndex);   // 0x00000001404E2850
void sub_00000001407FF2B0();   // 0x00000001407FF2B0

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct FuncNode_1407FF170
{
    unsigned int nId;                       // 0x00
    Object_140817B10* pParent;              // 0x08
    FuncNode_1407FF170* pNext;              // 0x10
    void* pProp;                            // 0x18
    unsigned long long nArity;              // 0x20
    bool bConst;                            // 0x28
    bool bStatic;                           // 0x29
    void* pfnRet;                           // 0x30
    void* pfnArg;                           // 0x38
    void* pfnInvoke;                        // 0x40

    FuncNode_1407FF170(Object_140817B10* pParentIn, void* pfnRetIn, void* pfnArgIn, void* pfnInvokeIn)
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

struct Factory_1407FF170
{
    void** ppProp;                          // 0x00
};

// 0x00000001407FF170
Factory_1407FF170* sub_00000001407FF170(void* pThis, Factory_1407FF170* pResult, unsigned int nId)
{
    Object_140817B10* pType = sub_0000000140817B10();
    static FuncNode_1407FF170 s_tNode(pType, (void*)&sub_0000000140817B10, (void*)&sub_00000001404E2850,
        (void*)&sub_00000001407FF2B0);
    FuncNode_1407FF170** ppIt = (FuncNode_1407FF170**)((char*)pType + 0x88);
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
