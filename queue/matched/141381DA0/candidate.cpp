// iblis: std:c++17
// Marks the handler active, replaces its task with a new one in 15 minutes, whose callback captures the owner, and runs
// 0x141381A80 on the owner. The callback is a small-buffer holder (its object inline, or on the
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

struct Allocator_141381DA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

Allocator_141381DA0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the process allocator, seen through the one slot this unit calls

struct HeldObject_141381DA0
{
    virtual ~HeldObject_141381DA0();
};

union Tagged14005F1C0
{
    unsigned long long nStorage;    // 0x00: the object's vtable when inline, else its address | 1
    unsigned char nFlags;           // 0x00: bit 0 set when the object is on the heap
};

void sub_000000014005F1C0(Tagged14005F1C0* pHolder);   // 0x000000014005F1C0

extern void* g_0000000141800018[];   // 0x0000000141800018

struct Callback_141381DA0
{
    union
    {
        void** pVtbl;
        Tagged14005F1C0 tHolder;
    };
    struct Owner_141381DA0* pOwner;
    char aSpare[0x18];

    Callback_141381DA0(struct Owner_141381DA0* pNewOwner)
    {
        pOwner = pNewOwner;
        pVtbl = g_0000000141800018;
    }
    ~Callback_141381DA0()
    {
        HeldObject_141381DA0* pObject = (tHolder.nFlags & 1) ? (HeldObject_141381DA0*)(tHolder.nStorage & ~1ull)
                                                            : (HeldObject_141381DA0*)this;
        if (pObject)
        {
            pObject->~HeldObject_141381DA0();
            sub_000000014005F1C0(&tHolder);
        }
    }
};

struct Scheduler_141381DA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Schedule(const String_140035890& tName, int nDelay, const Callback_141381DA0& tCallback);
    virtual void Cancel(void* pTask);
};
struct Owner_141381DA0;
void sub_0000000141381A80(Owner_141381DA0* pOwner);   // 0x0000000141381A80
// iblis: differs this unit's own view of the types; same registers and sizes

// The part of the owner that the caller sees; it stands 8 bytes into the owner.
struct Handler_141381DA0
{
    char unk0x000[0x20];
    Scheduler_141381DA0* pScheduler;        // 0x020
    char unk0x028[0x2F1 - 0x28];
    bool bActive;                           // 0x2F1
    char unk0x2F2[0x308 - 0x2F2];
    void* pTask;                            // 0x308

    void Restart();
};
struct Owner_141381DA0
{
    void* pVtbl;                            // 0x00
    Handler_141381DA0 tHandler;             // 0x08
};

inline String_140035890::~String_140035890()
{
    if (!(nCapacity & 0x8000000000000000))
    {
        char* p = pData;
        sub_0000000140BB4BD0()->Free(p);
    }
}

// 0x0000000141381DA0
void Handler_141381DA0::Restart()
{
    bActive = true;
    pScheduler->Cancel(pTask);
    Owner_141381DA0* pOwner = reinterpret_cast<Owner_141381DA0*>(reinterpret_cast<char*>(this) - 8);
    pTask = pScheduler->Schedule(MakeString("", 0), 900000, Callback_141381DA0(pOwner));
    sub_0000000141381A80(pOwner);
}
