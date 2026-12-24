// 0x00000001412439B0: destroys a record of Blizzard strings, two string-like buffers that drop their pointer,
// and three small polymorphic holders (tagged pointer: bit 0 set means the object is on the heap).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct String_1412439B0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10  negative: pData is the local buffer
    char aBuffer[16];           // 0x18
    ~String_1412439B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Buffer_1412439B0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10  negative: not owned
    ~Buffer_1412439B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct IHeld_1412439B0
{
    virtual void Destroy(int bFree);
};

struct Holder_1412439B0
{
    Tagged14005F1C0 tTag;       // 0x00
    char aStorage[0x20];        // 0x08
    ~Holder_1412439B0()
    {
        IHeld_1412439B0* pHeld = tTag.bHeap ? reinterpret_cast<IHeld_1412439B0*>(tTag.nValue & ~1ull)
                                            : reinterpret_cast<IHeld_1412439B0*>(this);
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTag);
        }
    }
};

struct Record_1412439B0
{
    String_1412439B0 s000, s028, s050, s078, s0A0;   // 0x000
    long long nPadC8;                               // 0x0C8
    String_1412439B0 s0D0;                          // 0x0D0
    long long nPadF8;                               // 0x0F8
    String_1412439B0 s100, s128;                    // 0x100
    Buffer_1412439B0 b150, b168;                    // 0x150
    char aPad180[0x18];                             // 0x180
    Holder_1412439B0 h198, h1C0, h1E8;              // 0x198
    long long nPad210;                              // 0x210
    String_1412439B0 s218;                          // 0x218
    ~Record_1412439B0();
};
static_assert(sizeof(Record_1412439B0) == 0x240, "layout");

// 0x00000001412439B0
Record_1412439B0::~Record_1412439B0()
{
}
