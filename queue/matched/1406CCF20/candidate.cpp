// 0x00000001406CCF20: allocates a 0x12D0-byte object, runs the base constructor, then sets this class's vtable
// and its kind byte at 0x12C8 to 0x2A.

class IAllocator_140666E10
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* sub_0000000140680400(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140680400
extern void* g_0000000141747078[];   // 0x0000000141747078

struct Object_1406CCF20
{
    void** pVtbl;                           // 0x00
    char aUnk08[0x12C8 - 0x8];
    unsigned char nKind;                    // 0x12C8
};

// 0x00000001406CCF20
Object_1406CCF20* sub_00000001406CCF20(void* pContext, void* pArg1, void* pArg2)
{
    // the allocator is declared opaque so the virtual call is not devirtualized
    Object_1406CCF20* pObject = static_cast<Object_1406CCF20*>(reinterpret_cast<IAllocator_140666E10*>((char*)&g_0000000141A87F18)->Alloc(0x12D0, 4));
    if (pObject)
    {
        sub_0000000140680400(pObject, pArg1, pArg2);
        pObject->pVtbl = g_0000000141747078;
        pObject->nKind = 0x2A;
        return pObject;
    }
    return nullptr;
}
