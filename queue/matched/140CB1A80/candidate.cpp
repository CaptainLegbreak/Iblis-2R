class Heap_140CB1A80
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_00000001417942A0[];   // 0x00000001417942A0

void* sub_00000001406927D0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001406927D0

struct Object_140CB1A80
{
    void** pVtbl;                               // 0x000
    char unk0x008[0x200];
    void* p208;                                 // 0x208
    void* p210;                                 // 0x210
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears the derived class's two members.
// 0x0000000140CB1A80
void* sub_0000000140CB1A80(void* pOwner, void* pFirst, void* pSecond)
{
    Object_140CB1A80* pObject = (Object_140CB1A80*)((Heap_140CB1A80*)((char*)&g_0000000141A87F18))->Alloc(0x218, 4);
    if (pObject)
    {
        sub_00000001406927D0(pObject, pFirst, pSecond);
        pObject->pVtbl = g_00000001417942A0;
        pObject->p208 = 0;
        pObject->p210 = 0;
        return pObject;
    }
    return 0;
}
