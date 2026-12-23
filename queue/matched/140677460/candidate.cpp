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

struct Panel_1406736F0
{
    ~Panel_1406736F0() noexcept;   // 0x00000001406736F0
};
struct Array_140678F90;
struct sub_00000001401C8AB0_Obj;
void sub_00000001401C8AB0(sub_00000001401C8AB0_Obj* pThis);   // 0x00000001401C8AB0
void sub_0000000140678F90(Array_140678F90* pArray);   // 0x0000000140678F90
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

struct Object_140677460
{
    char unk0x000[0x7A0];
    void* pData;                            // 0x7A0
    unsigned long long nSize;
    long long nCapacity;                    // 0x7B0  negative: storage not owned
};

// Scalar deleting destructor: frees the owned buffer at 0x7A0, runs the base destructor, then frees the 0x7B8-byte object when bit 0 of the flags is set (sized delete when bit 2 is also set).
// 0x0000000140677460
void* sub_0000000140677460(Object_140677460* pObject, unsigned int nFlags) noexcept
{
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pObject->pData = nullptr;
    }
    sub_00000001401C8AB0(reinterpret_cast<sub_00000001401C8AB0_Obj*>(pObject->unk0x000 + 0x570));
    sub_0000000140678F90(reinterpret_cast<Array_140678F90*>(pObject->unk0x000 + 0x558));
    reinterpret_cast<Panel_1406736F0*>(pObject)->~Panel_1406736F0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140677460*>((char*)&g_0000000141A87F18)->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x7B8);
    }
    return pObject;
}
