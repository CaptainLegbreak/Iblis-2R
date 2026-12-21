class Heap_140CB3910
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_0000000141794560[];   // 0x0000000141794560

void* sub_0000000140190540(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

struct Object_140CB3910
{
    void** pVtbl;                           // 0x000
    char aBase[0x198];                      // 0x008
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    char* pText;                            // 0x1B0
    unsigned long long nTextSize;           // 0x1B8
    unsigned long long nTextCapacity;       // 0x1C0
    char aTextBuffer[0x10];                 // 0x1C8
    void* p1D8;                             // 0x1D8
    void* p1E0;                             // 0x1E0
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Derived_140CB3910 : Object_140CB3910
{
    Derived_140CB3910(void* pFirst, void* pSecond)
    {
        sub_0000000140190540(this, pFirst, pSecond);
        pVtbl = g_0000000141794560;
        p1A0 = 0;
        p1A8 = 0;
        nTextSize = 0;
        pText = aTextBuffer;
        nTextCapacity = 0x800000000000000Full;
        pText[0] = 0;
        p1D8 = 0;
        p1E0 = 0;
    }
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears its own fields and its empty text.
// 0x0000000140CB3910
Object_140CB3910* sub_0000000140CB3910(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140CB3910*)g_0000000141A87F18)->Alloc(sizeof(Object_140CB3910), 4);
    return new (pMemory) Derived_140CB3910(pFirst, pSecond);
}
