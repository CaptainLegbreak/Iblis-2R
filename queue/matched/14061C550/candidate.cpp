// Scalar deleting destructor: drains the callback queue, raises the close event unless it was already raised, deletes
// the owned children, frees both arrays and the base, then frees the object when asked.

struct Heap_14061C550
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the stub definition takes no parameters; this caller passes the object and its size

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140138CB0;
Object_140138CB0* sub_0000000140138CB0();   // 0x0000000140138CB0
struct Deque_140138D30;
void sub_0000000140138D30(Deque_140138D30* pDeque);   // 0x0000000140138D30
void sub_0000000140583DC0();   // 0x0000000140583DC0
struct Registry_140244490;
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
void sub_000000014006E4A0(char* pTarget, const void* pEvent);   // 0x000000014006E4A0

struct Object_00000001405F7690
{
    const void* pVtbl;                          // 0x00
    char aUnknown08[0x68];
    ~Object_00000001405F7690();                 // 0x00000001405F7690
};

struct Child_14061C550
{
    virtual ~Child_14061C550();
};

template <class T>
struct Array_14061C550
{
    T* pData;                       // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10

    __forceinline ~Array_14061C550()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};
extern const char g_00000001416543A8[];   // 0x00000001416543A8

struct Obj_14061C550 : Object_00000001405F7690
{
    char aUnknown70[0x18];
    Array_14061C550<Child_14061C550*> tChildren;    // 0x88
    Array_14061C550<void*> tItems;                  // 0xA0
    char aUnknownB8[0x21];
    bool bClosed;                                   // 0xD9
    char aUnknownDA[0xE];

    __forceinline ~Obj_14061C550()
    {
        pVtbl = g_00000001416543A8;
        sub_0000000140138D30((Deque_140138D30*)sub_0000000140138CB0());
        sub_0000000140583DC0();
        if (!bClosed)
        {
            char nEvent = 0;
            sub_000000014006E4A0((char*)sub_0000000140244490() + 0x548, &nEvent);
        }
        Child_14061C550** ppEnd = tChildren.pData + tChildren.nCount;
        for (Child_14061C550** ppChild = tChildren.pData; ppChild != ppEnd; ++ppChild)
            delete *ppChild;
    }
};

// 0x000000014061C550
void* sub_000000014061C550(Obj_14061C550* pObject, unsigned int nFlags)
{
    pObject->Obj_14061C550::~Obj_14061C550();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_14061C550*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0xe8);
    }
    return pObject;
}
