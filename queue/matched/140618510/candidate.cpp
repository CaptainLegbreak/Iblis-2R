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
extern const char g_00000001416537E8[];   // 0x00000001416537E8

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

struct String_140618510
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

struct Object_140618510
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x578 - 0x8];
    String_140618510 t578;                  // 0x578
    String_140618510 t5A0;                  // 0x5A0
    char unk0x5C8[0x5D8 - 0x5C8];
    String_140618510 t5D8;                  // 0x5D8
    char unk0x600[0x608 - 0x600];
    String_140618510 t608;                  // 0x608
    String_140618510 t630;                  // 0x630
    char unk0x658[0x668 - 0x658];
    String_140618510 t668;                  // 0x668
};

// Scalar deleting destructor: frees its 6 strings, runs the base destructor, then frees the 0x698-byte object when
// bit 0 of the flags is set (sized delete when bit 2 is also set).
// 0x0000000140618510
void* sub_0000000140618510(Object_140618510* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_00000001416537E8;
    pObject->t668.Destroy();
    pObject->t630.Destroy();
    pObject->t608.Destroy();
    pObject->t5D8.Destroy();
    pObject->t5A0.Destroy();
    pObject->t578.Destroy();
    reinterpret_cast<Panel_140603E40*>(pObject)->~Panel_140603E40();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            reinterpret_cast<Allocator_140607BA0*>((char*)&g_0000000141998D18)->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x698);
    }
    return pObject;
}
