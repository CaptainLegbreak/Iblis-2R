struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* pSection);

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Callable_141305E30
{
    virtual void Destroy(unsigned int nFlags);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141305E30
{
    Tagged14005F1C0 tTagged;                // 0x00
    void* aStorage[4];                      // 0x08

    ~Function_141305E30()
    {
        Callable_141305E30* pHeld = tTagged.bHeap ? (Callable_141305E30*)(tTagged.nValue & ~1ull) : (Callable_141305E30*)this;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

// A string whose buffer is freed unless the top bit of the capacity marks it as not owned.
struct String_141305E30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~String_141305E30()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_1413066B0
{
    virtual ~Object_1413066B0();
};
struct Holder_141305E30
{
    Object_1413066B0* p;

    ~Holder_141305E30()
    {
        if (p)
            delete p;
    }
    __forceinline void Reset()
    {
        Object_1413066B0* pOld = p;
        p = nullptr;
        if (pOld)
            delete pOld;
    }
};
struct Lock_141305E30
{
    unsigned char aSection[0x28];           // 0x00

    ~Lock_141305E30() { DeleteCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(aSection)); }
};

struct Owner_1413066B0;
void sub_00000001413066B0(Owner_1413066B0* pOwner);   // 0x00000001413066B0

struct Owner_141305E30
{
    Function_141305E30 tFirst;              // 0x00
    Function_141305E30 tSecond;             // 0x28
    Function_141305E30 tThird;              // 0x50
    char pad78[0x88 - 0x78];
    String_141305E30 s88;                   // 0x88
    char padA0[0xB8 - 0xA0];
    Holder_141305E30 tB8;                   // 0xB8
    String_141305E30 sC0;                   // 0xC0
    char padD8[0x138 - 0xD8];
    String_141305E30 s138;                  // 0x138
    char pad150[0x160 - 0x150];
    String_141305E30 s160;                  // 0x160
    char pad178[0x190 - 0x178];
    String_141305E30 s190;                  // 0x190
    char pad1A8[0x1B8 - 0x1A8];
    Holder_141305E30 t1B8;                  // 0x1B8
    char pad1C0[0x1C8 - 0x1C0];
    Lock_141305E30 tLock;                   // 0x1C8

    ~Owner_141305E30();
};

// Stops the request, then lets go of the attached object, the texts and the callbacks.
// 0x0000000141305E30
Owner_141305E30::~Owner_141305E30()
{
    sub_00000001413066B0(reinterpret_cast<Owner_1413066B0*>(this));
    if (tB8.p)
    {
        tB8.Reset();
        tB8.Reset();
    }
}
