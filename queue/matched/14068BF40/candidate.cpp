// Scalar deleting destructor: drains the callback queue, raises the close event unless it was already raised, deletes
// the owned children, frees both arrays and the base, then frees the object when asked.

struct Heap_14068BF40
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_140167190;
Object_140167190* sub_0000000140167190();   // 0x0000000140167190
struct Deque_140167210;
void sub_0000000140167210(Deque_140167210* pDeque);   // 0x0000000140167210
void sub_00000001405F2BE0();   // 0x00000001405F2BE0
struct Registry_14028B4C0;
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const void* pEvent);   // 0x00000001400780C0

struct Object_0000000140666FD0
{
    const void* pVtbl;                          // 0x00
    char aUnknown08[0x68];
    ~Object_0000000140666FD0();                 // 0x0000000140666FD0
};

struct Child_14068BF40
{
    virtual ~Child_14068BF40();
};

template <class T>
struct Array_14068BF40
{
    T* pData;                       // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10

    __forceinline ~Array_14068BF40()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};
extern const char g_0000000141740BD8[];   // 0x0000000141740BD8

struct Obj_14068BF40 : Object_0000000140666FD0
{
    char aUnknown70[0x18];
    Array_14068BF40<Child_14068BF40*> tChildren;    // 0x88
    Array_14068BF40<void*> tItems;                  // 0xA0
    char aUnknownB8[0x21];
    bool bClosed;                                   // 0xD9
    char aUnknownDA[0xE];

    __forceinline ~Obj_14068BF40()
    {
        pVtbl = g_0000000141740BD8;
        sub_0000000140167210((Deque_140167210*)sub_0000000140167190());
        sub_00000001405F2BE0();
        if (!bClosed)
        {
            char nEvent = 0;
            sub_00000001400780C0((char*)sub_000000014028B4C0() + 0x548, &nEvent);
        }
        Child_14068BF40** ppEnd = tChildren.pData + tChildren.nCount;
        for (Child_14068BF40** ppChild = tChildren.pData; ppChild != ppEnd; ++ppChild)
            delete *ppChild;
    }
};

// 0x000000014068BF40
void* sub_000000014068BF40(Obj_14068BF40* pObject, unsigned int nFlags)
{
    pObject->Obj_14068BF40::~Obj_14068BF40();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_14068BF40*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0xe8);
    }
    return pObject;
}
