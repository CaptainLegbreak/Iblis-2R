class Heap_1401F2A10
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_00000001417214C8[];   // 0x00000001417214C8

struct Object_1401F2220;
Object_1401F2220* sub_00000001401F2220(Object_1401F2220* pThis, void* pArg1, void* pArg2);   // 0x00000001401F2220

struct Object_1401F2A10
{
    void** pVtbl;               // 0x000
    char a008[0x150];
    int n158;                   // 0x158
    int n15C;                   // 0x15C
    int n160;                   // 0x160
    float f164;                 // 0x164
    float f168;                 // 0x168
    float f16C;                 // 0x16C
    float f170;                 // 0x170
    float f174;                 // 0x174
    float f178;                 // 0x178
    float f17C;                 // 0x17C
    float f180;                 // 0x180
    float f184;                 // 0x184
    void* p188;                 // 0x188
    bool b190;                  // 0x190
    int n194;                   // 0x194
    void* p198;                 // 0x198
    float f1A0;                 // 0x1A0
};

// Allocates the object from the heap, runs the base constructor with the two arguments, then sets the derived
// defaults and installs the derived vtable.
// 0x00000001401F2A10
Object_1401F2A10* sub_00000001401F2A10(void* pFactory, void* pFirst, void* pSecond)
{
    Object_1401F2A10* pObject = static_cast<Object_1401F2A10*>(reinterpret_cast<Heap_1401F2A10*>(g_0000000141A87F18)->Alloc(0x1A8, 4));
    if (pObject)
    {
        sub_00000001401F2220(reinterpret_cast<Object_1401F2220*>(pObject), pFirst, pSecond);
        pObject->pVtbl = g_00000001417214C8;
        pObject->n158 = 50;
        pObject->n15C = 25;
        pObject->n160 = 0;
        pObject->f164 = 0.5f;
        pObject->f168 = 0.0f;
        pObject->f16C = 0.0f;
        pObject->f170 = 0.75f;
        pObject->f174 = 0.75f;
        pObject->f178 = 0.0f;
        pObject->f17C = 0.0f;
        pObject->f180 = 1.0f;
        pObject->f184 = 0.0f;
        pObject->p188 = nullptr;
        pObject->b190 = false;
        pObject->n194 = 0;
        pObject->p198 = nullptr;
        pObject->f1A0 = 1.0f;
        return pObject;
    }
    return nullptr;
}
