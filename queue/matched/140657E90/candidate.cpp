struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

class Heap_140657E90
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

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Object_1406579A0;
void sub_00000001406579A0(Object_1406579A0* pThis);   // 0x00000001406579A0

struct Target_140657E90
{
    virtual void Destroy(int nFlags);
};

// A callable kept in place, or on the heap when the low bit is set.
struct Slot_140657E90
{
    Tagged14005F1C0 tTagged;                // 0x00
    void* aStorage[4];                      // 0x08

    ~Slot_140657E90()
    {
        Target_140657E90* pTarget = tTagged.bHeap ? (Target_140657E90*)(tTagged.nValue & ~1ull) : (Target_140657E90*)this;
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

// An array that owns its memory unless the top bit of the capacity is set.
struct Array_140657E90
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Array_140657E90()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct String_140657E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    ~String_140657E90()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Buffer_140657E90
{
    void* pData;                            // 0x00

    ~Buffer_140657E90()
    {
        if (pData)
            ((Heap_140657E90*)((char*)&g_0000000141A87F18))->Free(pData);
    }
};

struct Flag_140657E90
{
    bool bSet;                              // 0x00

    ~Flag_140657E90() { bSet = false; }
};

struct Base_140657E90
{
    char unk0x00[0xF0];

    ~Base_140657E90() { sub_00000001406579A0((Object_1406579A0*)this); }
};

struct Widget_140657E90 : Base_140657E90
{
    String_140657E90 tName;                 // 0x0F0
    char unk0x118[0x11C - 0x118];
    Flag_140657E90 tHovered;                // 0x11C
    char unk0x11D[0x130 - 0x11D];
    Buffer_140657E90 tBuffer;               // 0x130
    char unk0x138[0x140 - 0x138];
    String_140657E90 tText;                 // 0x140
    char unk0x168[0x178 - 0x168];
    Slot_140657E90 tOnPress;                // 0x178
    Slot_140657E90 tOnRelease;              // 0x1A0
    char unk0x1C8[0x1D0 - 0x1C8];
    Array_140657E90 tFirst;                 // 0x1D0
    Array_140657E90 tSecond;                // 0x1E8

    ~Widget_140657E90();
};

// Destroys the widget's two arrays, its two callables, its texts and its buffer, then the base widget.
// 0x0000000140657E90
Widget_140657E90::~Widget_140657E90()
{
}
