class Heap_140D06830
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_000000014179AEA0[];   // 0x000000014179AEA0

void* sub_000000014066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

struct InlineString16_140D06830
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is aInline
    char aInline[0x10];                     // 0x18

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

struct Object_140D06830
{
    void** pVtbl;                           // 0x000
    char unk0x008[0x158];
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    InlineString16_140D06830 tText;         // 0x1B0
    void* p1D8;                             // 0x1D8
};

// Allocates the object from the heap, runs the base constructor with the two arguments, clears the extra fields
// and the empty string, and installs the derived vtable.
// 0x0000000140D06830
void* sub_0000000140D06830(void* pOwner, void* pFirst, void* pSecond)
{
    Object_140D06830* pObject = (Object_140D06830*)((Heap_140D06830*)g_0000000141A87F18)->Alloc(0x1B0, 4);
    if (pObject)
    {
        sub_000000014066E350(pObject, pFirst, pSecond);
        pObject->pVtbl = g_000000014179AEA0;
        pObject->p1A8 = nullptr;
        pObject->p1A0 = nullptr;
        pObject->tText.Init();
        pObject->p1D8 = nullptr;
    }
    else
    {
        pObject = nullptr;
    }
    return pObject;
}
