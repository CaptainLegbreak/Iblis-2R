class Allocator_0000000140D12830
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141722980[];   // 0x0000000141722980

void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

struct Object_140228EB0
{
    const void* pVtbl;
    char pad8[0x168 - 0x8];
    int nCount;                             // 0x168
    void* pFirst;                           // 0x170
    void* pLast;                            // 0x178
    int nState;                             // 0x180
};

// Allocates a 0x188-byte object (4-byte aligned), runs the base constructor, then sets its own vtable and clears its fields.
// 0x0000000140228EB0
Object_140228EB0* sub_0000000140228EB0(void* pUnused, void* pArg1, void* pArg2)
{
    Object_140228EB0* pObject = static_cast<Object_140228EB0*>(reinterpret_cast<Allocator_0000000140D12830*>((char*)&g_0000000141A87F18)->Alloc(0x188, 4));
    if (pObject)
    {
        Object_14066E350(pObject, pArg1, pArg2);
        pObject->pVtbl = g_0000000141722980;
        pObject->nCount = 0;
        pObject->pFirst = 0;
        pObject->pLast = 0;
        pObject->nState = 0;
        return pObject;
    }
    return nullptr;
}
