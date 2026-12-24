struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

class Heap_1405E8550
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Object_1405E8060;
void sub_00000001405E8060(Object_1405E8060* pThis);   // 0x00000001405E8060

struct Target_1405E8550
{
    virtual void Destroy(int nFlags);
};

// A callable kept in place, or on the heap when the low bit is set.
struct Slot_1405E8550
{
    Tagged14005F1C0 tTagged;                // 0x00
    void* aStorage[4];                      // 0x08

    ~Slot_1405E8550()
    {
        Target_1405E8550* pTarget = tTagged.bHeap ? (Target_1405E8550*)(tTagged.nValue & ~1ull) : (Target_1405E8550*)this;
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

// An array that owns its memory unless the top bit of the capacity is set.
struct Array_1405E8550
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Array_1405E8550()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct String_1405E8550
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    ~String_1405E8550()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Buffer_1405E8550
{
    void* pData;                            // 0x00

    ~Buffer_1405E8550()
    {
        if (pData)
            ((Heap_1405E8550*)((char*)&g_0000000141998D18))->Free(pData);
    }
};

struct Flag_1405E8550
{
    bool bSet;                              // 0x00

    ~Flag_1405E8550() { bSet = false; }
};

struct Base_1405E8550
{
    char unk0x00[0xF0];

    ~Base_1405E8550() { sub_00000001405E8060((Object_1405E8060*)this); }
};

struct Widget_1405E8550 : Base_1405E8550
{
    String_1405E8550 tName;                 // 0x0F0
    char unk0x118[0x11C - 0x118];
    Flag_1405E8550 tHovered;                // 0x11C
    char unk0x11D[0x130 - 0x11D];
    Buffer_1405E8550 tBuffer;               // 0x130
    char unk0x138[0x140 - 0x138];
    String_1405E8550 tText;                 // 0x140
    char unk0x168[0x178 - 0x168];
    Slot_1405E8550 tOnPress;                // 0x178
    Slot_1405E8550 tOnRelease;              // 0x1A0
    char unk0x1C8[0x1D0 - 0x1C8];
    Array_1405E8550 tFirst;                 // 0x1D0
    Array_1405E8550 tSecond;                // 0x1E8

    ~Widget_1405E8550();
};

// Destroys the widget's two arrays, its two callables, its texts and its buffer, then the base widget.
// 0x00000001405E8550
Widget_1405E8550::~Widget_1405E8550()
{
}
