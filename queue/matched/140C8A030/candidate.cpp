class Allocator_0000000140C8FDD0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416ACE08[];   // 0x00000001416ACE08

void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs the definition is a constructor; here it is called on memory this function has allocated

struct Object_140C8A030
{
    const void* pVtbl;
    char pad8[0x8D - 0x8];
    bool b8D;                               // 0x8D
    char pad8E[0x168 - 0x8E];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    bool b180;                              // 0x180
};

// Allocates a 0x188-byte object (4-byte aligned), runs the base constructor, then sets its own vtable and clears its fields.
// 0x0000000140C8A030
Object_140C8A030* sub_0000000140C8A030(void* pUnused, void* pArg1, void* pArg2)
{
    Object_140C8A030* pObject = static_cast<Object_140C8A030*>(reinterpret_cast<Allocator_0000000140C8FDD0*>((char*)&g_0000000141998D18)->Alloc(0x188, 4));
    if (pObject)
    {
        Object_1405FEA10(pObject, pArg1, pArg2);
        pObject->pVtbl = g_00000001416ACE08;
        pObject->p168 = nullptr;
        pObject->p170 = nullptr;
        pObject->p178 = nullptr;
        pObject->b180 = true;
        pObject->b8D = true;
        return pObject;
    }
    return nullptr;
}
