// iblis: std:c++17
struct Object_140817C20;
Object_140817C20* sub_0000000140817C20();   // 0x0000000140817C20
struct Object_14050B660;
Object_14050B660* sub_000000014050B660();   // 0x000000014050B660
void* sub_00000001404E2850(long long nIndex);   // 0x00000001404E2850
void sub_00000001407FEAE0();   // 0x00000001407FEAE0
// iblis: differs only its address is used here, for the node, which keeps it as an untyped pointer

struct FuncNode_1407FE9A0
{
    unsigned int nId;                       // 0x00
    Object_140817C20* pParent;              // 0x08
    FuncNode_1407FE9A0* pNext;              // 0x10
    void* pProp;                            // 0x18
    unsigned long long nArity;              // 0x20
    bool bConst;                            // 0x28
    bool bStatic;                           // 0x29
    void* pfnRet;                           // 0x30
    void* pfnArg;                           // 0x38
    void* pfnInvoke;                        // 0x40

    __forceinline FuncNode_1407FE9A0(Object_140817C20* pParentIn, void* pfnRetIn, void* pfnArgIn, void* pfnInvokeIn)
        : nId(0), pParent(pParentIn), pNext(nullptr), pProp(nullptr), nArity(4), bConst(false), bStatic(true), pfnRet(pfnRetIn), pfnArg(pfnArgIn), pfnInvoke(pfnInvokeIn)
    {
    }
};

struct Factory_1407FE9A0
{
    void** ppProp;                          // 0x00
};

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C
// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: our compiler moves the node's constant members to static data, the original stores them on the first call.
// The footer stands in a namespace so that the block stays in place. The node has no destructor.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
inline void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
extern __declspec(align(16)) FuncNode_1407FE9A0 g_0000000141F7C100;   // the node lies on a multiple of 16
extern FuncNode_1407FE9A0 g_0000000141F7C100;   // 0x0000000141F7C100
extern int g_0000000141F7A750;   // 0x0000000141F7A750

// EnTT meta_factory::func: the member function's static node, built once, then on every call given the id and put in the
// parent type's list of functions, which keeps one id's functions in the order of their number of arguments.
// 0x00000001407FE9A0
Factory_1407FE9A0* sub_00000001407FE9A0(void* pThis, Factory_1407FE9A0* pResult, unsigned int nId)
{
    Object_140817C20* pType = sub_0000000140817C20();
    if (g_0000000141F7A750 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F7A750);
        if (g_0000000141F7A750 == -1)
        {
            new (&g_0000000141F7C100) FuncNode_1407FE9A0(pType, (void*)&sub_000000014050B660, (void*)&sub_00000001404E2850, (void*)&sub_00000001407FEAE0);
            crt::_Init_thread_footer(&g_0000000141F7A750);
        }
    }
    FuncNode_1407FE9A0** ppIt = (FuncNode_1407FE9A0**)((char*)pType + 0x88);
    for (; *ppIt && (*ppIt)->nId != nId; ppIt = &(*ppIt)->pNext)
        ;
    for (; *ppIt && (*ppIt)->nId == nId && (*ppIt)->nArity < g_0000000141F7C100.nArity; ppIt = &(*ppIt)->pNext)
        ;
    g_0000000141F7C100.nId = nId;
    g_0000000141F7C100.pNext = *ppIt;
    *ppIt = &g_0000000141F7C100;
    pResult->ppProp = &g_0000000141F7C100.pProp;
    return pResult;
}
