class Heap_1401A4710
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct Widget_14066E3D0
{
    ~Widget_14066E3D0();   // 0x000000014066E3D0
};
struct Element_1401A5330;
void* sub_00000001401A5330(Element_1401A5330* pArray);   // 0x00000001401A5330

extern void* g_000000014171EBF0[];   // 0x000000014171EBF0

struct Object_1401A4710
{
    void** pVtbl;                   // 0x00
    char unk0x08[0x1D8 - 0x08];
    void* p1D8;                     // 0x1D8
    void* p1E0;                     // 0x1E0
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, releases the two members at
// +0x1D8 and +0x1E0 when set, runs the base destructor, then frees when bit 0 of the flags is set, through the
// sized delete when bit 2 is set and the heap otherwise.
// 0x00000001401A4710
void* sub_00000001401A4710(Object_1401A4710* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014171EBF0;
    if (pObject->p1D8)
        sub_00000001401A5330((Element_1401A5330*)pObject->p1D8);
    if (pObject->p1E0)
        sub_00000001401A5330((Element_1401A5330*)pObject->p1E0);
    ((Widget_14066E3D0*)((char*)pObject))->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1401A4710*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x1E8);
    }
    return pObject;
}
