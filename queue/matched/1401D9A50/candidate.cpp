class Heap_1401D9A50
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_0000000141635E70[];   // 0x0000000141635E70

void* sub_00000001401B06B0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401B06B0
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

struct InlineString16_1401D9A50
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

struct Object_1401D9A50
{
    void** pVtbl;                           // 0x000
    char unk0x008[0x5D8 - 0x008];
    void* p5D8;                             // 0x5D8
    void* p5E0;                             // 0x5E0
    void* p5E8;                             // 0x5E8
    int n5F0;                               // 0x5F0
    float f5F4;                             // 0x5F4
    InlineString16_1401D9A50 tText;         // 0x5F8
    int n620;                               // 0x620
    void* p628;                             // 0x628
    void* p630;                             // 0x630
    bool b638;                              // 0x638
};

// Allocates the object from the heap, runs the base constructor with the two arguments, clears the extra fields
// and the empty string, and installs the derived vtable.
// 0x00000001401D9A50
void* sub_00000001401D9A50(void* pOwner, void* pFirst, void* pSecond)
{
    Object_1401D9A50* pObject = (Object_1401D9A50*)((Heap_1401D9A50*)((char*)&g_0000000141998D18))->Alloc(0x640, 4);
    if (pObject)
    {
        sub_00000001401B06B0(pObject, pFirst, pSecond);
        pObject->pVtbl = (void**)g_0000000141635E70;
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
