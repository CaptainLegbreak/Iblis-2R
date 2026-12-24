// iblis: std:c++17
// Marks the handler active, replaces its task with a new one in 15 minutes, whose callback captures the owner, and runs
// 0x1412F3230 on the owner. The callback is a small-buffer holder (its object inline, or on the
// heap when the low bit of its first word is set), destroyed as in 0x140064930.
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
    return tString;
}

struct Allocator_1412F3550
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

Allocator_1412F3550* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the process allocator, seen through the one slot this unit calls

struct HeldObject_1412F3550
{
    virtual ~HeldObject_1412F3550();
};

union Tagged14005F1C0
{
    unsigned long long nStorage;    // 0x00: the object's vtable when inline, else its address | 1
    unsigned char nFlags;           // 0x00: bit 0 set when the object is on the heap
};

void sub_000000014005EF70(Tagged14005F1C0* pHolder);   // 0x000000014005EF70

extern void* g_00000001417136F8[];   // 0x00000001417136F8

struct Callback_1412F3550
{
    union
    {
        void** pVtbl;
        Tagged14005F1C0 tHolder;
    };
    struct Owner_1412F3550* pOwner;
    char aSpare[0x18];

    Callback_1412F3550(struct Owner_1412F3550* pNewOwner)
    {
        pOwner = pNewOwner;
        pVtbl = g_00000001417136F8;
    }
    ~Callback_1412F3550()
    {
        HeldObject_1412F3550* pObject = (tHolder.nFlags & 1) ? (HeldObject_1412F3550*)(tHolder.nStorage & ~1ull)
                                                            : (HeldObject_1412F3550*)this;
        if (pObject)
        {
            pObject->~HeldObject_1412F3550();
            sub_000000014005EF70(&tHolder);
        }
    }
};

struct Scheduler_1412F3550
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Schedule(const String_1400357E0& tName, int nDelay, const Callback_1412F3550& tCallback);
    virtual void Cancel(void* pTask);
};
struct Owner_1412F3550;
void sub_00000001412F3230(Owner_1412F3550* pOwner);   // 0x00000001412F3230
// iblis: differs this unit's own view of the types; same registers and sizes

// The part of the owner that the caller sees; it stands 8 bytes into the owner.
struct Handler_1412F3550
{
    char unk0x000[0x20];
    Scheduler_1412F3550* pScheduler;        // 0x020
    char unk0x028[0x2F9 - 0x28];
    bool bActive;                           // 0x2F9
    char unk0x2F2[0x310 - 0x2FA];
    void* pTask;                            // 0x310

    void Restart();
};
struct Owner_1412F3550
{
    void* pVtbl;                            // 0x00
    Handler_1412F3550 tHandler;             // 0x08
};

inline String_1400357E0::~String_1400357E0()
{
    if (!(nCapacity & 0x8000000000000000))
    {
        char* p = pData;
        sub_0000000140B3AC60()->Free(p);
    }
}

// 0x00000001412F3550
void Handler_1412F3550::Restart()
{
    bActive = true;
    pScheduler->Cancel(pTask);
    Owner_1412F3550* pOwner = reinterpret_cast<Owner_1412F3550*>(reinterpret_cast<char*>(this) - 8);
    pTask = pScheduler->Schedule(MakeString("", 0), 900000, Callback_1412F3550(pOwner));
    sub_00000001412F3230(pOwner);
}
