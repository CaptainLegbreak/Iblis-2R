class Heap_1401906B0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern char g_00000001417445B0[];   // 0x00000001417445B0

void* sub_0000000140190540(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

// A string with a 16-byte inline buffer; the top bit of the capacity marks the inline buffer in use.
struct String_1406AC160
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
struct Vector_1406AC160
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

struct Object_1406AC160
{
    void* pVtbl;                            // 0x000
    char _unk0x008[0x1A0 - 0x008];
    void* p1A0;                             // 0x1A0
    Vector_1406AC160 tVectorA;              // 0x1A8
    Vector_1406AC160 tVectorB;              // 0x1C0
    String_1406AC160 tFirst;                // 0x1D8
    String_1406AC160 tSecond;               // 0x200

    static void* operator new(unsigned long long nSize) noexcept
    {
        return ((Heap_1401906B0*)((char*)&g_0000000141A87F18))->Alloc(nSize, 4);
    }
    Object_1406AC160(void* pFirst, void* pSecond)
    {
        sub_0000000140190540(this, pFirst, pSecond);
        pVtbl = g_00000001417445B0;
        p1A0 = nullptr;
        tVectorA.Init();
        tVectorB.Init();
        tFirst.Init();
        tSecond.Init();
    }
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived
// vtable, clears its seven pointers and sets up its two empty strings.
// 0x00000001406AC160
void* sub_00000001406AC160(void* pOwner, void* pFirst, void* pSecond)
{
    return new Object_1406AC160(pFirst, pSecond);
}
