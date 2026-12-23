class Heap_140CEC390
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_00000001417944E0[];   // 0x00000001417944E0

struct sub_0000000140190540_Obj;
sub_0000000140190540_Obj* sub_0000000140190540(sub_0000000140190540_Obj* pThis, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs the caller passes the constructor two more arguments, which its body never reads

// The derived object: its own members after the base's.
struct Object_140CEC390
{
    void** pVtbl;                           // 0x00
    char aBase08[0x198];
    void* p1A0;                             // 0x1A0
    unsigned char a1A8[8];                  // 0x1A8
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears the two members.
// 0x0000000140CEC390
void* sub_0000000140CEC390(void* pOwner, void* pFirst, void* pSecond)
{
    Object_140CEC390* pObject = (Object_140CEC390*)((Heap_140CEC390*)((char*)&g_0000000141A87F18))->Alloc(0x1B0, 4);
    if (pObject)
    {
        sub_0000000140190540((sub_0000000140190540_Obj*)pObject, pFirst, pSecond);
        pObject->pVtbl = g_00000001417944E0;
        pObject->p1A0 = 0;
        pObject->a1A8[0] = 0;
        pObject->a1A8[1] = 0;
        pObject->a1A8[2] = 0;
        pObject->a1A8[3] = 0;
        pObject->a1A8[4] = 0;
        pObject->a1A8[5] = 0;
        pObject->a1A8[6] = 0;
        pObject->a1A8[7] = 0;
        return pObject;
    }
    return 0;
}
