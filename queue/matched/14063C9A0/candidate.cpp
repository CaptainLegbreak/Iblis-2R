class Heap_140159950
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern char g_00000001416579E0[];   // 0x00000001416579E0

void* sub_00000001401597E0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401597E0
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

// A string with a 16-byte inline buffer; the top bit of the capacity marks the inline buffer in use.
struct String_14063C9A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    void Init()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};

// A vector: first, last and end of storage.
struct Vector_14063C9A0
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
    void* pEnd;                             // 0x10

    void Init()
    {
        pFirst = nullptr;
        pLast = nullptr;
        pEnd = nullptr;
    }
};

struct Object_14063C9A0
{
    void* pVtbl;                            // 0x000
    char _unk0x008[0x1A0 - 0x008];
    void* p1A0;                             // 0x1A0
    Vector_14063C9A0 tVectorA;              // 0x1A8
    Vector_14063C9A0 tVectorB;              // 0x1C0
    String_14063C9A0 tFirst;                // 0x1D8
    String_14063C9A0 tSecond;               // 0x200

    static void* operator new(unsigned long long nSize) noexcept
    {
        return ((Heap_140159950*)((char*)&g_0000000141998D18))->Alloc(nSize, 4);
    }
    Object_14063C9A0(void* pFirst, void* pSecond)
    {
        sub_00000001401597E0(this, pFirst, pSecond);
        pVtbl = g_00000001416579E0;
        p1A0 = nullptr;
        tVectorA.Init();
        tVectorB.Init();
        tFirst.Init();
        tSecond.Init();
    }
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived
// vtable, clears its seven pointers and sets up its two empty strings.
// 0x000000014063C9A0
void* sub_000000014063C9A0(void* pOwner, void* pFirst, void* pSecond)
{
    return new Object_14063C9A0(pFirst, pSecond);
}
