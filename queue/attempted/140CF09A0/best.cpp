class Heap_140CF09A0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_0000000141799280[];   // 0x0000000141799280

void* sub_0000000140190540(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

struct Tail_140CF09A0
{
    void* p1A0 = nullptr;
    void* p1A8 = nullptr;
    void* p1B0 = nullptr;
    void* p1B8 = nullptr;
    void* p1C0 = nullptr;
};
struct Object_140CF09A0
{
    const void* pVtbl;
    unsigned char pad8[0x198];
    Tail_140CF09A0 tail;   // 0x1A0
};

inline Object_140CF09A0* Init_140CF09A0(Object_140CF09A0* pObject)
{
    pObject->tail = Tail_140CF09A0();
    pObject->pVtbl = g_0000000141799280;
    return pObject;
}

// Allocates the object from the heap, runs the base constructor with the two arguments, clears the five
// pointers at +0x1A0 and installs the derived vtable.
// 0x0000000140CF09A0
void* sub_0000000140CF09A0(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140CF09A0*)g_0000000141A87F18)->Alloc(0x1C8, 4);
    if (pMemory)
    {
        sub_0000000140190540(pMemory, pFirst, pSecond);
        return Init_140CF09A0(static_cast<Object_140CF09A0*>(pMemory));
    }
    return 0;
}
