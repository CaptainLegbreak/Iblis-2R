class Allocator_140674E50
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Object_1401F2220;
Object_1401F2220* sub_00000001401F2220(Object_1401F2220* pThis, void* pArg1, void* pArg2);   // 0x00000001401F2220

// Allocates a 0x158-byte object (4-byte aligned) and constructs it.
// 0x0000000140674E50
void* sub_0000000140674E50(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_140674E50*>((char*)&g_0000000141A87F18)->Alloc(0x158, 4);
    if (pMemory)
        return ((void*)sub_00000001401F2220((Object_1401F2220*)pMemory, pArg1, pArg2));
    return nullptr;
}
