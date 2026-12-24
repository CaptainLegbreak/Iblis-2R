class Heap_140159950
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416AE630[];   // 0x00000001416AE630

void* sub_00000001401871C0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401871C0
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

// Allocates the object from the heap, runs the base constructor with the two arguments and installs the derived vtable.
// 0x0000000140C8A8B0
void* sub_0000000140C8A8B0(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140159950*)((char*)&g_0000000141998D18))->Alloc(0xCA0, 4);
    if (pMemory)
    {
        sub_00000001401871C0(pMemory, pFirst, pSecond);
        *(void***)pMemory = g_00000001416AE630;
        return pMemory;
    }
    return 0;
}
