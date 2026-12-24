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
extern const char g_000000014165A360[];   // 0x000000014165A360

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

struct String_14065CD10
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
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

// The direction panel built by 0x14065CEF0.
struct Object_14065CD10
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x578 - 0x8];
    String_14065CD10 tName;                 // 0x578
    String_14065CD10 tUp;                   // 0x5A0
    String_14065CD10 tDown;                 // 0x5C8
    String_14065CD10 tLeft;                 // 0x5F0
    String_14065CD10 tRight;                // 0x618
};

// Scalar deleting destructor: frees the five names, runs the base destructor, then frees the 0x640-byte object when
// bit 0 of the flags is set (sized delete when bit 2 is also set).
// 0x000000014065CD10
void* sub_000000014065CD10(Object_14065CD10* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_000000014165A360;
    pObject->tRight.Destroy();
    pObject->tLeft.Destroy();
    pObject->tDown.Destroy();
    pObject->tUp.Destroy();
    pObject->tName.Destroy();
    reinterpret_cast<Panel_140603E40*>(pObject)->~Panel_140603E40();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140607BA0*>((char*)&g_0000000141998D18)->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x640);
    }
    return pObject;
}
