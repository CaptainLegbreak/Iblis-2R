class Heap_140159950
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern char g_0000000141657F98[];   // 0x0000000141657F98

void* sub_00000001401597E0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401597E0
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

struct Object_1406442A0
{
    void* pVtbl;                            // 0x000
    char _unk0x008[0x1A0 - 0x008];
    int nValue1A0;                          // 0x1A0
    int nValue1A4;                          // 0x1A4
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived
// vtable and sets its two defaults (5 and 10).
// 0x00000001406442A0
void* sub_00000001406442A0(void* pOwner, void* pFirst, void* pSecond)
{
    Object_1406442A0* pObject = (Object_1406442A0*)((Heap_140159950*)((char*)&g_0000000141998D18))->Alloc(0x1A8, 4);
    if (pObject)
    {
        sub_00000001401597E0(pObject, pFirst, pSecond);
        pObject->nValue1A0 = 5;
        pObject->pVtbl = g_0000000141657F98;
        pObject->nValue1A4 = 10;
        return pObject;
    }
    return 0;
}
