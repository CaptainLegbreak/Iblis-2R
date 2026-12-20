// iblis: std:c++17
// Schedules the "PingClientKillTask" on the owner's scheduler, after half the owner's interval, with a callback that
// captures the owner; keeps the task handle. The callback is a small-buffer holder (its object inline, or on the
// heap when the low bit of its first word is set), destroyed as in 0x1407C0770.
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
    return tString;
}

struct Allocator_141373F60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

Allocator_141373F60* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the process allocator, seen through the one slot this unit calls

struct HeldObject_141373F60
{
    virtual ~HeldObject_141373F60();
};

union Tagged14005F1C0
{
    unsigned long long nStorage;    // 0x00: the object's vtable when inline, else its address | 1
    unsigned char nFlags;           // 0x00: bit 0 set when the object is on the heap
};

void sub_000000014005F1C0(Tagged14005F1C0* pHolder);   // 0x000000014005F1C0

extern void* g_00000001417FF920[];   // 0x00000001417FF920

struct Callback_141373F60
{
    union
    {
        void** pVtbl;
        Tagged14005F1C0 tHolder;
    };
    struct Owner_141373F60* pOwner;
    char aSpare[0x18];

    Callback_141373F60(struct Owner_141373F60* pNewOwner)
    {
        pOwner = pNewOwner;
        pVtbl = g_00000001417FF920;
    }
    ~Callback_141373F60()
    {
        HeldObject_141373F60* pObject = (tHolder.nFlags & 1) ? (HeldObject_141373F60*)(tHolder.nStorage & ~1ull)
                                                            : (HeldObject_141373F60*)this;
        if (pObject)
        {
            pObject->~HeldObject_141373F60();
            sub_000000014005F1C0(&tHolder);
        }
    }
};

struct Scheduler_141373F60
{
    virtual void* Schedule(const String_140035890& tName, int nDelay, const Callback_141373F60& tCallback);
};

struct Owner_141373F60
{
    char _unk0x00[0x18];
    Scheduler_141373F60* pScheduler;   // 0x18
    char _unk0x20[0xB4];
    int nInterval;                      // 0xD4
    char _unk0xD8[0xE8];
    void* pPingTask;                    // 0x1C0

    void SchedulePingKill();
};

inline String_140035890::~String_140035890()
{
    if (!(nCapacity & 0x8000000000000000))
    {
        char* p = pData;
        sub_0000000140BB4BD0()->Free(p);
    }
}

// 0x0000000141373F60
void Owner_141373F60::SchedulePingKill()
{
    pPingTask = pScheduler->Schedule(MakeString("PingClientKillTask", 0x12), nInterval / 2,
                                     Callback_141373F60(this));
}
