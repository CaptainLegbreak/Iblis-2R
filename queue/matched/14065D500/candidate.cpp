// 0x000000014065D500: allocates a 0x12D0-byte object, runs the base constructor, then sets this class's vtable
// and its kind byte at 0x12C8 to 0x2A.

class IAllocator_1405F74D0
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void* sub_0000000140610A60(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140610A60
extern void* g_000000014165A4A8[];   // 0x000000014165A4A8

struct Object_14065D500
{
    void** pVtbl;                           // 0x00
    char aUnk08[0x12C8 - 0x8];
    unsigned char nKind;                    // 0x12C8
};

// 0x000000014065D500
Object_14065D500* sub_000000014065D500(void* pContext, void* pArg1, void* pArg2)
{
    // the allocator is declared opaque so the virtual call is not devirtualized
    Object_14065D500* pObject = static_cast<Object_14065D500*>(reinterpret_cast<IAllocator_1405F74D0*>((char*)&g_0000000141998D18)->Alloc(0x12D0, 4));
    if (pObject)
    {
        sub_0000000140610A60(pObject, pArg1, pArg2);
        pObject->pVtbl = g_000000014165A4A8;
        pObject->nKind = 0x2A;
        return pObject;
    }
    return nullptr;
}
