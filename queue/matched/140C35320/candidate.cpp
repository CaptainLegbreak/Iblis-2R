class Heap_140C35320
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416A6CB0[];   // 0x00000001416A6CB0

void* sub_0000000140622C40(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140622C40

struct Object_140C35320
{
    void** pVtbl;                               // 0x000
    char unk0x008[0x200];
    void* p208;                                 // 0x208
    void* p210;                                 // 0x210
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears the derived class's two members.
// 0x0000000140C35320
void* sub_0000000140C35320(void* pOwner, void* pFirst, void* pSecond)
{
    Object_140C35320* pObject = (Object_140C35320*)((Heap_140C35320*)((char*)&g_0000000141998D18))->Alloc(0x218, 4);
    if (pObject)
    {
        sub_0000000140622C40(pObject, pFirst, pSecond);
        pObject->pVtbl = g_00000001416A6CB0;
        pObject->p208 = 0;
        pObject->p210 = 0;
        return pObject;
    }
    return 0;
}
