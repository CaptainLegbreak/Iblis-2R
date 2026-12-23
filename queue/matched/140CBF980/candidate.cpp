// Scalar deleting destructor: destroys the array, the 7 members and the base, then frees the object when asked.

class Heap_140CBF980
{
public:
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

struct Widget_14066E3D0
{
    virtual ~Widget_14066E3D0();   // 0x000000014066E3D0
    char aPad[0x160];
};

struct Elem_140CBF980
{
    char aPad[0x190];
    ~Elem_140CBF980();   // 0x0000000140CBFAD0
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_140CBF980
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10

    __forceinline ~Array_140CBF980()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};
extern const char g_0000000141795AA0[];   // 0x0000000141795AA0

struct Obj_140CBF980 : Widget_14066E3D0
{
    Elem_140CBF980 aItems[7];       // 0x168
    char aUnknownC58[0x48];
    Array_140CBF980 tArray;         // 0xCA0
    char aTail[0x10];

    __forceinline ~Obj_140CBF980() { *reinterpret_cast<const void**>(this) = g_0000000141795AA0; }
};

// 0x0000000140CBF980
void* sub_0000000140CBF980(Obj_140CBF980* pObject, unsigned int nFlags)
{
    pObject->Obj_140CBF980::~Obj_140CBF980();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140CBF980*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0xcc8);
    }
    return pObject;
}
