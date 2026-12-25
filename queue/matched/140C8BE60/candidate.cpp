class Allocator_0000000140C8FDD0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416AEAB0[];   // 0x00000001416AEAB0

void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs the definition is a constructor; here it is called on memory this function has allocated

// An empty tree: the anchor's child is null and its ends point at itself.
struct Tree_140C8BE60
{
    void* pRoot;                            // 0x00
    void* pFirst;                           // 0x08
    void* pLast;                            // 0x10
    bool bColor;                            // 0x18
    unsigned long long nSize;               // 0x20
    void Init()
    {
        pRoot = nullptr;
        pFirst = this;
        pLast = this;
        bColor = false;
        nSize = 0;
    }
};
struct Object_140C8BE60
{
    const void* pVtbl;
    char pad8[0x8D - 0x8];
    bool b8D;                               // 0x8D
    char pad8E[0x168 - 0x8E];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    bool b180;                              // 0x180
    Tree_140C8BE60 t188;                           // 0x188
    void* p1B0;                             // 0x1B0
    Tree_140C8BE60 t1B8;                           // 0x1B8
};

// Allocates a 0x1E0-byte object (4-byte aligned), runs the base constructor, then sets its own vtable and clears its fields.
// 0x0000000140C8BE60
Object_140C8BE60* sub_0000000140C8BE60(void* pUnused, void* pArg1, void* pArg2)
{
    Object_140C8BE60* pObject = static_cast<Object_140C8BE60*>(reinterpret_cast<Allocator_0000000140C8FDD0*>((char*)&g_0000000141998D18)->Alloc(0x1E0, 4));
    if (pObject)
    {
        Object_1405FEA10(pObject, pArg1, pArg2);
        pObject->pVtbl = g_00000001416AEAB0;
        pObject->p168 = nullptr;
        pObject->p170 = nullptr;
        pObject->p178 = nullptr;
        pObject->b180 = true;
        pObject->t188.Init();
        pObject->t1B8.Init();
        pObject->b8D = true;
        pObject->p1B0 = nullptr;
    }
    else
    {
        pObject = nullptr;
    }
    return pObject;
}
