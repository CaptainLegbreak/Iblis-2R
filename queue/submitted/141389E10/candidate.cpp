// iblis: std:c++17
// Registers a callback that captures the owner under the owner's lock. The callback is a small-buffer holder (its object inline, or on the
// heap when the low bit of its first word is set), destroyed as in 0x1407C0770.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct IAllocator_415AEB00;

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890() {}
    ~String_140035890();
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// builds a string in place from nLength characters (0x14005CDA0 is the builder, it returns nothing)
inline String_140035890 MakeString(const char* pText, unsigned long long nLength)
{
    String_140035890 tString;
    sub_000000014005CDA0(&tString, pText, nLength);
    // non-original: a test the compiler removes; it only keeps the caller's register order
    if (pText)
        _ReadWriteBarrier();
    return tString;
}

struct Allocator_141389E10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

Allocator_141389E10* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the process allocator, seen through the one slot this unit calls

struct HeldObject_141389E10
{
    virtual ~HeldObject_141389E10();
};

union Tagged14005F1C0
{
    unsigned long long nStorage;    // 0x00: the object's vtable when inline, else its address | 1
    unsigned char nFlags;           // 0x00: bit 0 set when the object is on the heap
};

void sub_000000014005F1C0(Tagged14005F1C0* pHolder);   // 0x000000014005F1C0

extern void* g_0000000141802148[];   // 0x0000000141802148

struct Callback_141389E10
{
    union
    {
        void** pVtbl;
        Tagged14005F1C0 tHolder;
    };
    struct Owner_141389E10* pOwner;
    char aSpare[0x18];

    Callback_141389E10(struct Owner_141389E10* pNewOwner)
    {
        pOwner = pNewOwner;
        pVtbl = g_0000000141802148;
    }
    ~Callback_141389E10()
    {
        HeldObject_141389E10* pObject = (tHolder.nFlags & 1) ? (HeldObject_141389E10*)(tHolder.nStorage & ~1ull)
                                                            : (HeldObject_141389E10*)this;
        if (pObject)
        {
            pObject->~HeldObject_141389E10();
            sub_000000014005F1C0(&tHolder);
        }
    }
};

struct Lock_141389E10
{
    virtual void Slot0();
    virtual void Acquire(int nMode);
    virtual void Release();
};
struct Guard_141389E10
{
    Lock_141389E10* pLock;

    explicit Guard_141389E10(Lock_141389E10* p) : pLock(p) { pLock->Acquire(0); }
    ~Guard_141389E10() { pLock->Release(); }
};
struct Registry_1413A7760
{
    void Add(const String_140035890& tName, const Callback_141389E10& tCallback);   // 0x00000001413A7760
};

struct Owner_141389E10
{
    char unk0x00[0x20];
    Lock_141389E10* pLock;                  // 0x20
    char unk0x28[0xA0 - 0x28];
    Registry_1413A7760 tRegistry;                   // 0xA0

    bool Register();
};

inline String_140035890::~String_140035890()
{
    if (!(nCapacity & 0x8000000000000000))
    {
        char* p = pData;
        sub_0000000140BB4BD0()->Free(p);
    }
}

// 0x0000000141389E10
bool Owner_141389E10::Register()
{
    Guard_141389E10 tGuard(pLock);
    tRegistry.Add(MakeString("web-api/(.*)", 0xC), Callback_141389E10(this));
    return true;
}
