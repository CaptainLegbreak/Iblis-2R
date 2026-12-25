class Heap_140C8CDA0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416AEB50[];   // 0x00000001416AEB50

struct Object_1405E8120;
Object_1405E8120* sub_00000001405E8120(Object_1405E8120* pMemory, void* pFirst, void* pSecond);   // 0x00000001405E8120

// The derived object: its own members after the base's.
struct Object_140C8CDA0
{
    void** pVtbl;                           // 0x00
    char aBase08[0x1F8];
    void* p168;                             // 0x168
    unsigned char a170[4];                  // 0x170
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears the two members.
// 0x0000000140C8CDA0
void* sub_0000000140C8CDA0(void* pOwner, void* pFirst, void* pSecond)
{
    Object_140C8CDA0* pObject = (Object_140C8CDA0*)((Heap_140C8CDA0*)((char*)&g_0000000141998D18))->Alloc(0x210, 4);
    if (pObject)
    {
        sub_00000001405E8120(reinterpret_cast<Object_1405E8120*>(pObject), pFirst, pSecond);
        pObject->pVtbl = g_00000001416AEB50;
        pObject->p168 = 0;
        pObject->a170[0] = 0;
        pObject->a170[1] = 0;
        pObject->a170[2] = 0;
        pObject->a170[3] = 0;
        return pObject;
    }
    return 0;
}
