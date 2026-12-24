class Heap_140C69150
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416AB4C0[];   // 0x00000001416AB4C0

void* Base_140649500(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FD100

// Allocates the object from the heap, runs the base constructor with the two arguments and clears the field at +0xA88 and installs the derived vtable.
// 0x0000000140C69150
void* sub_0000000140C69150(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140C69150*)((char*)&g_0000000141998D18))->Alloc(0xA90, 4);
    if (pMemory)
    {
        Base_140649500(pMemory, pFirst, pSecond);
        *(int*)((char*)pMemory + 0xA88) = 0;
        *(void***)pMemory = g_00000001416AB4C0;
        return pMemory;
    }
    return 0;
}
