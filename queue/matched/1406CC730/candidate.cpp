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
extern const char g_0000000141746F68[];   // 0x0000000141746F68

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

struct String_1406CC730
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: the text is in aBuffer
    char aBuffer[16];

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// The direction panel built by 0x1406CC910.
struct Object_1406CC730
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x578 - 0x8];
    String_1406CC730 tName;                 // 0x578
    String_1406CC730 tUp;                   // 0x5A0
    String_1406CC730 tDown;                 // 0x5C8
    String_1406CC730 tLeft;                 // 0x5F0
    String_1406CC730 tRight;                // 0x618
};

// Scalar deleting destructor: frees the five names, runs the base destructor, then frees the 0x640-byte object when
// bit 0 of the flags is set (sized delete when bit 2 is also set).
// 0x00000001406CC730
void* sub_00000001406CC730(Object_1406CC730* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_0000000141746F68;
    pObject->tRight.Destroy();
    pObject->tLeft.Destroy();
    pObject->tDown.Destroy();
    pObject->tUp.Destroy();
    pObject->tName.Destroy();
    reinterpret_cast<Panel_1406736F0*>(pObject)->~Panel_1406736F0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140677460*>((char*)&g_0000000141A87F18)->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x640);
    }
    return pObject;
}
