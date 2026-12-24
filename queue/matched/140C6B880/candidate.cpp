class Heap_140C6B880
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416A6EF0[];   // 0x00000001416A6EF0

struct sub_00000001401597E0_Obj;
sub_00000001401597E0_Obj* sub_00000001401597E0(sub_00000001401597E0_Obj* pThis, void* pFirst, void* pSecond);   // 0x00000001401597E0
// iblis: differs the caller passes the constructor two more arguments, which its body never reads

// The derived object: its own members after the base's.
struct Object_140C6B880
{
    void** pVtbl;                           // 0x00
    char aBase08[0x198];
    void* p1A0;                             // 0x1A0
    unsigned char a1A8[8];                  // 0x1A8
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears the two members.
// 0x0000000140C6B880
void* sub_0000000140C6B880(void* pOwner, void* pFirst, void* pSecond)
{
    Object_140C6B880* pObject = (Object_140C6B880*)((Heap_140C6B880*)((char*)&g_0000000141998D18))->Alloc(0x1B0, 4);
    if (pObject)
    {
        sub_00000001401597E0((sub_00000001401597E0_Obj*)pObject, pFirst, pSecond);
        pObject->pVtbl = g_00000001416A6EF0;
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
