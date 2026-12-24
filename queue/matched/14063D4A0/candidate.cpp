// 0x000000014063D4A0: allocates a 0x90-byte object, runs the base constructor, then sets this class's vtable
// and turns on its flag at 0x88.

class IAllocator_1405F74D0
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Object_1405F75A0;
Object_1405F75A0* sub_00000001405F75A0(Object_1405F75A0* pThis, const char* szName, void* pOwner);   // 0x00000001405F75A0
extern void* g_00000001416505E8[];   // 0x00000001416505E8

struct Object_14063D4A0
{
    void** pVtbl;                           // 0x00
    char aUnk08[0x88 - 0x8];
    bool bFlag;                             // 0x88
};

// 0x000000014063D4A0
Object_14063D4A0* sub_000000014063D4A0(void* pContext, void* pArg1, void* pArg2)
{
    // the allocator is declared opaque so the virtual call is not devirtualized
    Object_14063D4A0* pObject = static_cast<Object_14063D4A0*>(reinterpret_cast<IAllocator_1405F74D0*>((char*)&g_0000000141998D18)->Alloc(0x90, 4));
    if (pObject)
    {
        ((void*)sub_00000001405F75A0((Object_1405F75A0*)pObject, (const char*)pArg1, pArg2));
        pObject->pVtbl = g_00000001416505E8;
        pObject->bFlag = true;
        return pObject;
    }
    return nullptr;
}
