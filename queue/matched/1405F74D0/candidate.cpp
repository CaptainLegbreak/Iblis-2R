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

// 0x00000001405F74D0
void* sub_00000001405F74D0(void* pContext, void* pArg1, void* pArg2)
{
    // the allocator is declared opaque so the virtual call is not devirtualized
    void* pMemory = reinterpret_cast<IAllocator_1405F74D0*>((char*)&g_0000000141998D18)->Alloc(0x88, 4);
    if (pMemory)
    {
        return ((void*)sub_00000001405F75A0((Object_1405F75A0*)pMemory, (const char*)pArg1, pArg2));
    }
    return nullptr;
}
