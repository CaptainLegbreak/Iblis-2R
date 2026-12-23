struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* pSection);

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Callable_141394C90
{
    virtual void Destroy(unsigned int nFlags);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141394C90
{
    Tagged14005F1C0 tTagged;                // 0x00
    void* aStorage[4];                      // 0x08

    ~Function_141394C90()
    {
        Callable_141394C90* pHeld = tTagged.bHeap ? (Callable_141394C90*)(tTagged.nValue & ~1ull) : (Callable_141394C90*)this;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

// A string whose buffer is freed unless the top bit of the capacity marks it as not owned.
struct String_141394C90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~String_141394C90()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_141395510
{
    virtual ~Object_141395510();
};
struct Holder_141394C90
{
    Object_141395510* p;

    ~Holder_141394C90()
    {
        if (p)
            delete p;
    }
    __forceinline void Reset()
    {
        Object_141395510* pOld = p;
        p = nullptr;
        if (pOld)
            delete pOld;
    }
};
struct Lock_141394C90
{
    unsigned char aSection[0x28];           // 0x00

    ~Lock_141394C90() { DeleteCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(aSection)); }
};

struct Owner_141395510;
void sub_0000000141395510(Owner_141395510* pOwner);   // 0x0000000141395510

struct Owner_141394C90
{
    Function_141394C90 tFirst;              // 0x00
    Function_141394C90 tSecond;             // 0x28
    Function_141394C90 tThird;              // 0x50
    char pad78[0x88 - 0x78];
    String_141394C90 s88;                   // 0x88
    char padA0[0xB8 - 0xA0];
    Holder_141394C90 tB8;                   // 0xB8
    String_141394C90 sC0;                   // 0xC0
    char padD8[0x138 - 0xD8];
    String_141394C90 s138;                  // 0x138
    char pad150[0x160 - 0x150];
    String_141394C90 s160;                  // 0x160
    char pad178[0x190 - 0x178];
    String_141394C90 s190;                  // 0x190
    char pad1A8[0x1B8 - 0x1A8];
    Holder_141394C90 t1B8;                  // 0x1B8
    char pad1C0[0x1C8 - 0x1C0];
    Lock_141394C90 tLock;                   // 0x1C8

    ~Owner_141394C90();
};

// Stops the request, then lets go of the attached object, the texts and the callbacks.
// 0x0000000141394C90
Owner_141394C90::~Owner_141394C90()
{
    sub_0000000141395510(reinterpret_cast<Owner_141395510*>(this));
    if (tB8.p)
    {
        tB8.Reset();
        tB8.Reset();
    }
}
