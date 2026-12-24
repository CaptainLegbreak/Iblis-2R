class Heap_140653310
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_0000000141659650[];   // 0x0000000141659650

struct Object_1405F75A0;
Object_1405F75A0* sub_00000001405F75A0(Object_1405F75A0* pThis, const char* szName, void* pOwner);   // 0x00000001405F75A0

struct Object_140653310
{
    void** pVtbl;           // 0x00
    char a08[0x80];
    int n88;                // 0x88
    float f8C;              // 0x8C
    float f90;              // 0x90
    float f94;              // 0x94
    float f98;              // 0x98
    float f9C;              // 0x9C
    float fA0;              // 0xA0
    float fA4;              // 0xA4
    float fA8;              // 0xA8
    float fAC;              // 0xAC
    float fB0;              // 0xB0
    float fB4;              // 0xB4
    void* pB8;              // 0xB8
    void* pC0;              // 0xC0
    void* pC8;              // 0xC8
    void* pD0;              // 0xD0
    void* pD8;              // 0xD8
};

// Allocates the object from the heap, runs the base constructor with the name and owner, then sets up the
// derived members (unit scales, everything else cleared) and installs the derived vtable.
// 0x0000000140653310
Object_140653310* sub_0000000140653310(void* pFactory, const char* szName, void* pOwner)
{
    Object_140653310* pObject = static_cast<Object_140653310*>(reinterpret_cast<Heap_140653310*>((char*)&g_0000000141998D18)->Alloc(0xE0, 4));
    if (pObject)
    {
        sub_00000001405F75A0(reinterpret_cast<Object_1405F75A0*>(pObject), szName, pOwner);
        pObject->pVtbl = g_0000000141659650;
        pObject->n88 = 0;
        pObject->f8C = 1.0f;
        pObject->f90 = 0.0f;
        pObject->f94 = 1.0f;
        pObject->f98 = 1.0f;
        pObject->f9C = 1.0f;
        pObject->fA0 = 0.0f;
        pObject->fA4 = 0.0f;
        pObject->fA8 = 0.0f;
        pObject->fAC = 0.0f;
        pObject->fB0 = 0.0f;
        pObject->fB4 = 0.0f;
        pObject->pB8 = nullptr;
        pObject->pC0 = nullptr;
        pObject->pC8 = nullptr;
        pObject->pD0 = nullptr;
        pObject->pD8 = nullptr;
        return pObject;
    }
    return nullptr;
}
