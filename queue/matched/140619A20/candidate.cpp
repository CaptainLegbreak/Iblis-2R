class Allocator_140607BA0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_0000000141653AD8[];   // 0x0000000141653AD8

struct Panel_140603E40
{
    ~Panel_140603E40() noexcept;   // 0x0000000140603E40
};
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the sized delete takes the block and its size; the definition was generated from a body that forwards them

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_000000014005CC00_Handle { void* pHandle; void* pUnk08; long long nId; };
void sub_000000014005CC00(sub_000000014005CC00_Handle*); // 0x000000014005CC00
struct String_1400357E0 { char* pData; unsigned long long nSize,nCapacity; char aBuffer[16]; ~String_1400357E0() { sub_000000014005CC00((sub_000000014005CC00_Handle*)this); } };

// A heap buffer whose capacity is negative when it does not own its storage.
struct Buffer_140619A20
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Names_140619A20
{
    String_1400357E0 aNames[16];
};

struct Object_140619A20
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x558 - 0x8];
    Names_140619A20 tNames;                 // 0x558
    char unk0x7D8[0x8B8 - 0x7D8];
    void* pBlock;                           // 0x8B8
    char unk0x8C0[0x8D8 - 0x8C0];
    Buffer_140619A20 tFirst;                // 0x8D8
    char unk0x8F0[0x900 - 0x8F0];
    Buffer_140619A20 tSecond;               // 0x900
    char unk0x918[0x948 - 0x918];
    Buffer_140619A20 tThird;                // 0x948
    char unk0x960[0x978 - 0x960];
};

// Scalar deleting destructor: frees the three owned buffers and the block, destroys the 16 names, runs the base
// destructor, then frees the 0x978-byte object when bit 0 of the flags is set (sized delete when bit 2 is also set).
// 0x0000000140619A20
void* sub_0000000140619A20(Object_140619A20* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_0000000141653AD8;
    pObject->tThird.Destroy();
    pObject->tSecond.Destroy();
    pObject->tFirst.Destroy();
    if (pObject->pBlock)
        reinterpret_cast<Allocator_140607BA0*>((char*)&g_0000000141998D18)->Free(pObject->pBlock);
    pObject->tNames.~Names_140619A20();
    reinterpret_cast<Panel_140603E40*>(pObject)->~Panel_140603E40();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140607BA0*>((char*)&g_0000000141998D18)->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x978);
    }
    return pObject;
}
