// iblis: std:c++17
// Schedules the "PingClientKillTask" on the owner's scheduler, after half the owner's interval, with a callback that
// captures the owner; keeps the task handle. The callback is a small-buffer holder (its object inline, or on the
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

struct Allocator_1412E52B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

Allocator_1412E52B0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the process allocator, seen through the one slot this unit calls

struct HeldObject_1412E52B0
{
    virtual ~HeldObject_1412E52B0();
};

union Tagged14005F1C0
{
    unsigned long long nStorage;    // 0x00: the object's vtable when inline, else its address | 1
    unsigned char nFlags;           // 0x00: bit 0 set when the object is on the heap
};

void sub_000000014005EF70(Tagged14005F1C0* pHolder);   // 0x000000014005EF70

extern void* g_00000001417127A0[];   // 0x00000001417127A0

struct Callback_1412E52B0
{
    union
    {
        void** pVtbl;
        Tagged14005F1C0 tHolder;
    };
    struct Owner_1412E52B0* pOwner;
    char aSpare[0x18];

    Callback_1412E52B0(struct Owner_1412E52B0* pNewOwner)
    {
        pOwner = pNewOwner;
        pVtbl = g_00000001417127A0;
    }
    ~Callback_1412E52B0()
    {
        HeldObject_1412E52B0* pObject = (tHolder.nFlags & 1) ? (HeldObject_1412E52B0*)(tHolder.nStorage & ~1ull)
                                                            : (HeldObject_1412E52B0*)this;
        if (pObject)
        {
            pObject->~HeldObject_1412E52B0();
            sub_000000014005EF70(&tHolder);
        }
    }
};

struct Scheduler_1412E52B0
{
    virtual void* Schedule(const String_1400357E0& tName, int nDelay, const Callback_1412E52B0& tCallback);
};

struct Owner_1412E52B0
{
    char _unk0x00[0x18];
    Scheduler_1412E52B0* pScheduler;   // 0x18
    char _unk0x20[0xBC];
    int nInterval;                      // 0xD4
    char _unk0xD8[0xE8];
    void* pPingTask;                    // 0x1C0

    void SchedulePingKill();
};

inline String_1400357E0::~String_1400357E0()
{
    if (!(nCapacity & 0x8000000000000000))
    {
        char* p = pData;
        sub_0000000140B3AC60()->Free(p);
    }
}

// 0x00000001412E52B0
void Owner_1412E52B0::SchedulePingKill()
{
    pPingTask = pScheduler->Schedule(MakeString("PingClientKillTask", 0x12), nInterval / 2,
                                     Callback_1412E52B0(this));
}
