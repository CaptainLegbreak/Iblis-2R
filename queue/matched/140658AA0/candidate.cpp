class Heap_140658AA0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_0000000141659F40[];   // 0x0000000141659F40

struct Object_1405F75A0;
Object_1405F75A0* sub_00000001405F75A0(Object_1405F75A0* pThis, const char* szName, void* pOwner);   // 0x00000001405F75A0


// Allocates the object from the heap, runs the base constructor with the two arguments,
// clears the pointer at +0x88 and installs the derived vtable.
// 0x0000000140658AA0
void* sub_0000000140658AA0(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140658AA0*)((char*)&g_0000000141998D18))->Alloc(0x90, 4);
    if (pMemory)
    {
        ((void*)sub_00000001405F75A0((Object_1405F75A0*)pMemory, (const char*)pFirst, pSecond));
        *(void**)((char*)pMemory + 0x88) = 0;
        *(void***)pMemory = g_0000000141659F40;
        return pMemory;
    }
    return 0;
}
