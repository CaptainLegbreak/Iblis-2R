// iblis: std:c++17
struct Object_140817D30;
Object_140817D30* sub_0000000140817D30();   // 0x0000000140817D30
struct Object_14050ADD0;
Object_14050ADD0* sub_000000014050ADD0();   // 0x000000014050ADD0
void sub_000000014083B3A0();   // 0x000000014083B3A0
// iblis: differs only its address is used here, for the node, which keeps it as an untyped pointer
void sub_000000014083B4F0();   // 0x000000014083B4F0
// iblis: differs only its address is used here, for the node, which keeps it as an untyped pointer

struct DataNode_1407FE210
{
    unsigned int nId;                       // 0x00
    Object_140817D30* pParent;              // 0x08
    DataNode_1407FE210* pNext;              // 0x10
    void* pProp;                            // 0x18
    bool bStatic;                           // 0x20
    void* pfnType;                          // 0x28
    void* pfnSet;                           // 0x30
    void* pfnGet;                           // 0x38

    __forceinline DataNode_1407FE210(Object_140817D30* pParentIn, void* pfnTypeIn, void* pfnSetIn, void* pfnGetIn)
        : nId(0), pParent(pParentIn), pNext(nullptr), pProp(nullptr), bStatic(false), pfnType(pfnTypeIn), pfnSet(pfnSetIn), pfnGet(pfnGetIn)
    {
    }
};

struct Factory_1407FE210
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
extern __declspec(align(16)) DataNode_1407FE210 g_0000000141F7AA20;   // the node lies on a multiple of 16
extern DataNode_1407FE210 g_0000000141F7AA20;   // 0x0000000141F7AA20
extern int g_0000000141F7A918;   // 0x0000000141F7A918

// EnTT meta_factory::data: the member's static data node, built once (id 0, parent type, the type/set/get functions), then
// on every call given the id and pushed onto the parent type's data list; returns a factory on the node's property list.
// 0x00000001407FE210
Factory_1407FE210* sub_00000001407FE210(void* pThis, Factory_1407FE210* pResult, unsigned int nId)
{
    Object_140817D30* pType = sub_0000000140817D30();
    if (g_0000000141F7A918 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F7A918);
        if (g_0000000141F7A918 == -1)
        {
            new (&g_0000000141F7AA20) DataNode_1407FE210(pType, (void*)&sub_000000014050ADD0, (void*)&sub_000000014083B3A0, (void*)&sub_000000014083B4F0);
            crt::_Init_thread_footer(&g_0000000141F7A918);
        }
    }
    g_0000000141F7AA20.nId = nId;
    g_0000000141F7AA20.pNext = *(DataNode_1407FE210**)((char*)pType + 0x80);
    *(DataNode_1407FE210**)((char*)pType + 0x80) = &g_0000000141F7AA20;
    pResult->ppProp = &g_0000000141F7AA20.pProp;
    return pResult;
}
