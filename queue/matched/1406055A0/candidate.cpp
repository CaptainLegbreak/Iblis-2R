class Allocator_1406055A0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Object_1401AFB00;
Object_1401AFB00* sub_00000001401AFB00(Object_1401AFB00* pThis, void* pArg1, void* pArg2);   // 0x00000001401AFB00

// Allocates a 0x158-byte object (4-byte aligned) and constructs it.
// 0x00000001406055A0
void* sub_00000001406055A0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_1406055A0*>((char*)&g_0000000141998D18)->Alloc(0x158, 4);
    if (pMemory)
        return ((void*)sub_00000001401AFB00((Object_1401AFB00*)pMemory, pArg1, pArg2));
    return nullptr;
}
