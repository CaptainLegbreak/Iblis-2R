// iblis: std:c++17
struct Object_140817D30;
Object_140817D30* sub_0000000140817D30();   // 0x0000000140817D30
struct Object_1404D6A90;
Object_1404D6A90* sub_00000001404D6A90();   // 0x00000001404D6A90
void sub_000000014083B990();   // 0x000000014083B990
// iblis: differs only its address is used here, for the node, which keeps it as an untyped pointer
void sub_000000014083BAD0();   // 0x000000014083BAD0
// iblis: differs only its address is used here, for the node, which keeps it as an untyped pointer

struct DataNode_1407FE3F0
{
    unsigned int nId;                       // 0x00
    Object_140817D30* pParent;              // 0x08
    DataNode_1407FE3F0* pNext;              // 0x10
    void* pProp;                            // 0x18
    bool bStatic;                           // 0x20
    void* pfnType;                          // 0x28
    void* pfnSet;                           // 0x30
    void* pfnGet;                           // 0x38

    __forceinline DataNode_1407FE3F0(Object_140817D30* pParentIn, void* pfnTypeIn, void* pfnSetIn, void* pfnGetIn)
        : nId(0), pParent(pParentIn), pNext(nullptr), pProp(nullptr), bStatic(false), pfnType(pfnTypeIn), pfnSet(pfnSetIn), pfnGet(pfnGetIn)
    {
    }
};

struct Factory_1407FE3F0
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
extern __declspec(align(16)) DataNode_1407FE3F0 g_0000000141F7D670;   // the node lies on a multiple of 16
extern DataNode_1407FE3F0 g_0000000141F7D670;   // 0x0000000141F7D670
extern int g_0000000141F7BC30;   // 0x0000000141F7BC30

// EnTT meta_factory::data: the member's static data node, built once (id 0, parent type, the type/set/get functions), then
// on every call given the id and pushed onto the parent type's data list; returns a factory on the node's property list.
// 0x00000001407FE3F0
Factory_1407FE3F0* sub_00000001407FE3F0(void* pThis, Factory_1407FE3F0* pResult, unsigned int nId)
{
    Object_140817D30* pType = sub_0000000140817D30();
    if (g_0000000141F7BC30 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F7BC30);
        if (g_0000000141F7BC30 == -1)
        {
            new (&g_0000000141F7D670) DataNode_1407FE3F0(pType, (void*)&sub_00000001404D6A90, (void*)&sub_000000014083B990, (void*)&sub_000000014083BAD0);
            crt::_Init_thread_footer(&g_0000000141F7BC30);
        }
    }
    g_0000000141F7D670.nId = nId;
    g_0000000141F7D670.pNext = *(DataNode_1407FE3F0**)((char*)pType + 0x80);
    *(DataNode_1407FE3F0**)((char*)pType + 0x80) = &g_0000000141F7D670;
    pResult->ppProp = &g_0000000141F7D670.pProp;
    return pResult;
}
