class Heap_1401906B0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern char g_0000000141744B68[];   // 0x0000000141744B68

void* sub_0000000140190540(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

struct Object_1406B3A90
{
    void* pVtbl;                            // 0x000
    char _unk0x008[0x1A0 - 0x008];
    int nValue1A0;                          // 0x1A0
    int nValue1A4;                          // 0x1A4
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived
// vtable and sets its two defaults (5 and 10).
// 0x00000001406B3A90
void* sub_00000001406B3A90(void* pOwner, void* pFirst, void* pSecond)
{
    Object_1406B3A90* pObject = (Object_1406B3A90*)((Heap_1401906B0*)((char*)&g_0000000141A87F18))->Alloc(0x1A8, 4);
    if (pObject)
    {
        sub_0000000140190540(pObject, pFirst, pSecond);
        pObject->nValue1A0 = 5;
        pObject->pVtbl = g_0000000141744B68;
        pObject->nValue1A4 = 10;
        return pObject;
    }
    return 0;
}
