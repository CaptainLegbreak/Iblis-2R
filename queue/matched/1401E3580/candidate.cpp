class Heap_140CB23A0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_0000000141636650[];   // 0x0000000141636650

void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs this caller still passes its two arguments in rdx and r8; the base constructor itself takes only this

// Allocates the object from the heap, runs the base constructor with the two arguments and installs the derived vtable.
// 0x00000001401E3580
void* sub_00000001401E3580(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140CB23A0*)((char*)&g_0000000141998D18))->Alloc(0x168, 4);
    if (pMemory)
    {
        Object_1405FEA10(pMemory, pFirst, pSecond);
        *(void***)pMemory = g_0000000141636650;
        return pMemory;
    }
    return 0;
}
