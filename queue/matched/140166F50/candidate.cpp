class Heap_140166F50
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct Widget_1405FEA90
{
    ~Widget_1405FEA90();   // 0x00000001405FEA90
};
struct Element_140167B70;
void* sub_0000000140167B70(Element_140167B70* pArray);   // 0x0000000140167B70

extern void* g_0000000141632BD8[];   // 0x0000000141632BD8

struct Object_140166F50
{
    void** pVtbl;                   // 0x00
    char unk0x08[0x1D8 - 0x08];
    void* p1D8;                     // 0x1D8
    void* p1E0;                     // 0x1E0
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, releases the two members at
// +0x1D8 and +0x1E0 when set, runs the base destructor, then frees when bit 0 of the flags is set, through the
// sized delete when bit 2 is set and the heap otherwise.
// 0x0000000140166F50
void* sub_0000000140166F50(Object_140166F50* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141632BD8;
    if (pObject->p1D8)
        sub_0000000140167B70((Element_140167B70*)pObject->p1D8);
    if (pObject->p1E0)
        sub_0000000140167B70((Element_140167B70*)pObject->p1E0);
    ((Widget_1405FEA90*)((char*)pObject))->~Widget_1405FEA90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140166F50*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x1E8);
    }
    return pObject;
}
