class Heap_1406B6AB0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_0000000141745098[];   // 0x0000000141745098

void* sub_0000000140190540(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

struct Object_1406B6AB0
{
    void** pVtbl;               // 0x000
    char a008[0x198];
    bool b1A0;                  // 0x1A0
    bool b1A1;                  // 0x1A1
    char a1A2[6];
    void* p1A8;                 // 0x1A8
    void* p1B0;                 // 0x1B0
    void* p1B8;                 // 0x1B8
    bool b1C0;                  // 0x1C0
    char a1C1[7];
    void* p1C8;                 // 0x1C8
    bool b1D0;                  // 0x1D0
    bool b1D1;                  // 0x1D1
    char a1D2[0xE];
    long long n1E0;             // 0x1E0
    void* p1E8;                 // 0x1E8
    void* p1F0;                 // 0x1F0
    void* p1F8;                 // 0x1F8
    void* p200;                 // 0x200
    bool b208;                  // 0x208
    bool b209;                  // 0x209
};

// Allocates the object from the heap, runs the base constructor with the two arguments, then sets up the derived
// members (a limit of ten billion, everything else cleared or set) and installs the derived vtable.
// 0x00000001406B6AB0
Object_1406B6AB0* sub_00000001406B6AB0(void* pFactory, void* pFirst, void* pSecond)
{
    Object_1406B6AB0* pObject = static_cast<Object_1406B6AB0*>(reinterpret_cast<Heap_1406B6AB0*>(g_0000000141A87F18)->Alloc(0x210, 4));
    if (pObject)
    {
        sub_0000000140190540(pObject, pFirst, pSecond);
        pObject->pVtbl = g_0000000141745098;
        pObject->b1A0 = true;
        pObject->b1A1 = false;
        pObject->b1C0 = true;
        pObject->n1E0 = 10000000000;
        pObject->p1A8 = nullptr;
        pObject->p1B0 = nullptr;
        pObject->p1B8 = nullptr;
        pObject->p1E8 = nullptr;
        pObject->p1F0 = nullptr;
        pObject->p1F8 = nullptr;
        pObject->p200 = nullptr;
        pObject->b208 = false;
        pObject->b209 = false;
        pObject->p1C8 = nullptr;
        pObject->b1D0 = false;
        pObject->b1D1 = false;
        return pObject;
    }
    return nullptr;
}
