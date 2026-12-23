// 0x00000001406ACC60: allocates a 0x90-byte object, runs the base constructor, then sets this class's vtable
// and turns on its flag at 0x88.

class IAllocator_140666E10
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Object_140666EE0;
Object_140666EE0* sub_0000000140666EE0(Object_140666EE0* pThis, const char* szName, void* pOwner);   // 0x0000000140666EE0
extern void* g_000000014173D618[];   // 0x000000014173D618

struct Object_1406ACC60
{
    void** pVtbl;                           // 0x00
    char aUnk08[0x88 - 0x8];
    bool bFlag;                             // 0x88
};

// 0x00000001406ACC60
Object_1406ACC60* sub_00000001406ACC60(void* pContext, void* pArg1, void* pArg2)
{
    // the allocator is declared opaque so the virtual call is not devirtualized
    Object_1406ACC60* pObject = static_cast<Object_1406ACC60*>(reinterpret_cast<IAllocator_140666E10*>((char*)&g_0000000141A87F18)->Alloc(0x90, 4));
    if (pObject)
    {
        ((void*)sub_0000000140666EE0((Object_140666EE0*)pObject, (const char*)pArg1, pArg2));
        pObject->pVtbl = g_000000014173D618;
        pObject->bFlag = true;
        return pObject;
    }
    return nullptr;
}
