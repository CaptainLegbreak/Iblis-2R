class Allocator_140677460
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141740760[];   // 0x0000000141740760

struct Panel_1406736F0
{
    ~Panel_1406736F0() noexcept;   // 0x00000001406736F0
};
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the sized delete takes the block and its size; the definition was generated from a body that forwards them

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_000000014005CBF0_Handle { void* pHandle; void* pUnk08; long long nId; };
void sub_000000014005CBF0(sub_000000014005CBF0_Handle*); // 0x000000014005CBF0
struct String_140035890 { char* pData; unsigned long long nSize,nCapacity; char aBuffer[16]; ~String_140035890() { sub_000000014005CBF0((sub_000000014005CBF0_Handle*)this); } };

// A heap buffer whose capacity is negative when it does not own its storage.
struct Buffer_140689410
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Names_140689410
{
    String_140035890 aNames[16];
};

struct Object_140689410
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x558 - 0x8];
    Names_140689410 tNames;                 // 0x558
    char unk0x7D8[0x8B8 - 0x7D8];
    void* pBlock;                           // 0x8B8
    char unk0x8C0[0x8D8 - 0x8C0];
    Buffer_140689410 tFirst;                // 0x8D8
    char unk0x8F0[0x900 - 0x8F0];
    Buffer_140689410 tSecond;               // 0x900
    char unk0x918[0x948 - 0x918];
    Buffer_140689410 tThird;                // 0x948
    char unk0x960[0x978 - 0x960];
};

// Scalar deleting destructor: frees the three owned buffers and the block, destroys the 16 names, runs the base
// destructor, then frees the 0x978-byte object when bit 0 of the flags is set (sized delete when bit 2 is also set).
// 0x0000000140689410
void* sub_0000000140689410(Object_140689410* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_0000000141740760;
    pObject->tThird.Destroy();
    pObject->tSecond.Destroy();
    pObject->tFirst.Destroy();
    if (pObject->pBlock)
        reinterpret_cast<Allocator_140677460*>((char*)&g_0000000141A87F18)->Free(pObject->pBlock);
    pObject->tNames.~Names_140689410();
    reinterpret_cast<Panel_1406736F0*>(pObject)->~Panel_1406736F0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140677460*>((char*)&g_0000000141A87F18)->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x978);
    }
    return pObject;
}
