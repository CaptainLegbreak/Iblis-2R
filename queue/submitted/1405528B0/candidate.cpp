// iblis: std:c++17
// EnTT meta_factory::func: the function's static node, built once (id 0, parent type, the return-type, argument and
// invoke functions, four arguments, static), then on every call given the id and linked into the parent type's
// function list after the overloads with the same id and fewer arguments; returns a factory on the node's
// property list.
struct Object_140578C30;
Object_140578C30* sub_0000000140578C30();   // 0x0000000140578C30
struct Object_14057A070;
Object_14057A070* sub_000000014057A070();   // 0x000000014057A070
void* sub_0000000140551100(long long nIndex);   // 0x0000000140551100
void sub_00000001405529F0();   // 0x00000001405529F0

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct FuncNode_1405528B0
{
    unsigned int nId;                       // 0x00
    Object_140578C30* pParent;              // 0x08
    FuncNode_1405528B0* pNext;              // 0x10
    void* pProp;                            // 0x18
    unsigned long long nArity;              // 0x20
    bool bConst;                            // 0x28
    bool bStatic;                           // 0x29
    void* pfnRet;                           // 0x30
    void* pfnArg;                           // 0x38
    void* pfnInvoke;                        // 0x40

    FuncNode_1405528B0(Object_140578C30* pParentIn, void* pfnRetIn, void* pfnArgIn, void* pfnInvokeIn)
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

struct Factory_1405528B0
{
    void** ppProp;                          // 0x00
};

// 0x00000001405528B0
Factory_1405528B0* sub_00000001405528B0(void* pThis, Factory_1405528B0* pResult, unsigned int nId)
{
    Object_140578C30* pType = sub_0000000140578C30();
    static FuncNode_1405528B0 s_tNode(pType, (void*)&sub_000000014057A070, (void*)&sub_0000000140551100,
        (void*)&sub_00000001405529F0);
    FuncNode_1405528B0** ppIt = (FuncNode_1405528B0**)((char*)pType + 0x88);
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
