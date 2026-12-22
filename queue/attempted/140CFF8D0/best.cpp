class Heap_1406C2BF0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_000000014179A1E0[];   // 0x000000014179A1E0

struct Object_140666EE0;
Object_140666EE0* sub_0000000140666EE0(Object_140666EE0* pThis, const char* szName, void* pOwner);   // 0x0000000140666EE0

struct Object_140CFF8D0
{
    void** pVtbl;           // 0x00
    char a08[0x80];
    float f88;                // 0x88
    float f8C;                // 0x8C
    float f90;                // 0x90
    float f94;                // 0x94
    float f98;                // 0x98
    float f9C;                // 0x9C
    float fA0;                // 0xA0
    float fA4;                // 0xA4
    bool bA8;                 // 0xA8
    char padA9[0x7];
    bool bB0;                 // 0xB0
    char padB1[0x3];
    float fB4;                // 0xB4
    char padB8[0x8];
    float fC0;                // 0xC0
    float fC4;                // 0xC4
    float fC8;                // 0xC8
    float fCC;                // 0xCC
    float fD0;                // 0xD0
    float fD4;                // 0xD4
    float fD8;                // 0xD8
    float fDC;                // 0xDC
    float fE0;                // 0xE0
    float fE4;                // 0xE4
    float fE8;                // 0xE8
    bool bEC;                 // 0xEC
};
static_assert(sizeof(Object_140CFF8D0) == 0xF0, "object size");

// Allocates the object from the heap, runs the base constructor with the name and owner, then installs the
// derived vtable and sets up the derived members (unit scales, everything else cleared).
// 0x0000000140CFF8D0
Object_140CFF8D0* sub_0000000140CFF8D0(void* pFactory, const char* szName, void* pOwner)
{
    Object_140CFF8D0* pObject = static_cast<Object_140CFF8D0*>(reinterpret_cast<Heap_1406C2BF0*>(g_0000000141A87F18)->Alloc(0xF0, 4));
    if (pObject)
    {
        sub_0000000140666EE0(reinterpret_cast<Object_140666EE0*>(pObject), szName, pOwner);
        pObject->f88 = 0.0f;
        pObject->f8C = 0.0f;
        pObject->f90 = 0.0f;
        pObject->f94 = 1.0f;
        pObject->f98 = 0.0f;
        pObject->f9C = 0.0f;
        pObject->fA0 = 0.0f;
        pObject->fA4 = 0.0f;
        pObject->bA8 = false;
        pObject->bB0 = false;
        pObject->fB4 = 1.0f;
        pObject->fC0 = 0.0f;
        pObject->fC4 = 0.0f;
        pObject->fC8 = 0.0f;
        pObject->fCC = 1.0f;
        pObject->fD0 = 0.0f;
        pObject->fD4 = 0.0f;
        pObject->fD8 = 0.0f;
        pObject->fDC = 1.0f;
        pObject->fE0 = 1.0f;
        pObject->pVtbl = g_000000014179A1E0;
        pObject->fE4 = 0.0f;
        pObject->fE8 = 0.0f;
        pObject->bEC = false;
        return pObject;
    }
    return nullptr;
}
