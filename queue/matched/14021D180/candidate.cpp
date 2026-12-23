class Heap_14021D180
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_00000001417220C0[];   // 0x00000001417220C0

void* sub_00000001401F2DD0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401F2DD0
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

struct InlineString16_14021D180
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

struct Object_14021D180
{
    void** pVtbl;                           // 0x000
    char unk0x008[0x5D8 - 0x008];
    void* p5D8;                             // 0x5D8
    void* p5E0;                             // 0x5E0
    void* p5E8;                             // 0x5E8
    int n5F0;                               // 0x5F0
    float f5F4;                             // 0x5F4
    InlineString16_14021D180 tText;         // 0x5F8
    int n620;                               // 0x620
    void* p628;                             // 0x628
    void* p630;                             // 0x630
    bool b638;                              // 0x638
};

// Allocates the object from the heap, runs the base constructor with the two arguments, clears the extra fields
// and the empty string, and installs the derived vtable.
// 0x000000014021D180
void* sub_000000014021D180(void* pOwner, void* pFirst, void* pSecond)
{
    Object_14021D180* pObject = (Object_14021D180*)((Heap_14021D180*)((char*)&g_0000000141A87F18))->Alloc(0x640, 4);
    if (pObject)
    {
        sub_00000001401F2DD0(pObject, pFirst, pSecond);
        pObject->pVtbl = (void**)g_00000001417220C0;
        pObject->p5D8 = nullptr;
        pObject->p5E0 = nullptr;
        pObject->p5E8 = nullptr;
        pObject->n5F0 = 0;
        pObject->f5F4 = 1.0f;
        pObject->tText.Init();
        pObject->n620 = 0;
        pObject->p628 = nullptr;
        pObject->p630 = nullptr;
        pObject->b638 = false;
    }
    else
    {
        pObject = nullptr;
    }
    return pObject;
}
