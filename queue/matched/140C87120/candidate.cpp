class Heap_140C87120
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416ADD40[];   // 0x00000001416ADD40

struct Object_1405F75A0;
Object_1405F75A0* sub_00000001405F75A0(Object_1405F75A0* pThis, const char* szName, void* pOwner);   // 0x00000001405F75A0

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable and clears the pointers at +0x88 and +0x90.
// 0x0000000140C87120
void* sub_0000000140C87120(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140C87120*)((char*)&g_0000000141998D18))->Alloc(0x98, 4);
    if (pMemory)
    {
        ((void*)sub_00000001405F75A0((Object_1405F75A0*)pMemory, (const char*)pFirst, pSecond));
        *(void***)pMemory = g_00000001416ADD40;
        *(void**)((char*)pMemory + 0x88) = 0;
        *(void**)((char*)pMemory + 0x90) = 0;
        return pMemory;
    }
    return 0;
}
