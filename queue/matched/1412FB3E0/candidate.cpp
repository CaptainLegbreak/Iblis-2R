// iblis: std:c++17
// Registers a callback that captures the owner under the owner's lock. The callback is a small-buffer holder (its object inline, or on the
// heap when the low bit of its first word is set), destroyed as in 0x140064930.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct IAllocator_415AEB00;

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0() {}
    ~String_1400357E0();
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// builds a string in place from nLength characters (0x14005CDB0 is the builder, it returns nothing)
inline String_1400357E0 MakeString(const char* pText, unsigned long long nLength)
{
    String_1400357E0 tString;
    sub_000000014005CDB0(&tString, pText, nLength);
    // non-original: a test the compiler removes; it only keeps the caller's register order
    if (pText)
        _ReadWriteBarrier();
    return tString;
}

struct Allocator_1412FB3E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

Allocator_1412FB3E0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the process allocator, seen through the one slot this unit calls

struct HeldObject_1412FB3E0
{
    virtual ~HeldObject_1412FB3E0();
};

union Tagged14005F1C0
{
    unsigned long long nStorage;    // 0x00: the object's vtable when inline, else its address | 1
    unsigned char nFlags;           // 0x00: bit 0 set when the object is on the heap
};

void sub_000000014005EF70(Tagged14005F1C0* pHolder);   // 0x000000014005EF70

extern void* g_0000000141715008[];   // 0x0000000141715008

struct Callback_1412FB3E0
{
    union
    {
        void** pVtbl;
        Tagged14005F1C0 tHolder;
    };
    struct Owner_1412FB3E0* pOwner;
    char aSpare[0x18];

    Callback_1412FB3E0(struct Owner_1412FB3E0* pNewOwner)
    {
        pOwner = pNewOwner;
        pVtbl = g_0000000141715008;
    }
    ~Callback_1412FB3E0()
    {
        HeldObject_1412FB3E0* pObject = (tHolder.nFlags & 1) ? (HeldObject_1412FB3E0*)(tHolder.nStorage & ~1ull)
                                                            : (HeldObject_1412FB3E0*)this;
        if (pObject)
        {
            pObject->~HeldObject_1412FB3E0();
            sub_000000014005EF70(&tHolder);
        }
    }
};

struct Lock_1412FB3E0
{
    virtual void Slot0();
    virtual void Acquire(int nMode);
    virtual void Release();
};
struct Guard_1412FB3E0
{
    Lock_1412FB3E0* pLock;

    explicit Guard_1412FB3E0(Lock_1412FB3E0* p) : pLock(p) { pLock->Acquire(0); }
    ~Guard_1412FB3E0() { pLock->Release(); }
};
struct Registry_141318A20
{
    void Add(const String_1400357E0& tName, const Callback_1412FB3E0& tCallback);   // 0x0000000141318A20
};

struct Owner_1412FB3E0
{
    char unk0x00[0x20];
    Lock_1412FB3E0* pLock;                  // 0x20
    char unk0x28[0xA0 - 0x28];
    Registry_141318A20 tRegistry;                   // 0xA0

    bool Register();
};

inline String_1400357E0::~String_1400357E0()
{
    if (!(nCapacity & 0x8000000000000000))
    {
        char* p = pData;
        sub_0000000140B3AC60()->Free(p);
    }
}

// 0x00000001412FB3E0
bool Owner_1412FB3E0::Register()
{
    Guard_1412FB3E0 tGuard(pLock);
    tRegistry.Add(MakeString("web-api/(.*)", 0xC), Callback_1412FB3E0(this));
    return true;
}
