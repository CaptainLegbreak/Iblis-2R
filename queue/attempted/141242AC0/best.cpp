#include <string.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

struct Record_1412439B0
{
    char pad0[0x100];
    const char* pReason;                    // 0x100
    char pad108[0x240 - 0x108];

    ~Record_1412439B0();                    // 0x00000001412439B0
};

struct Time_141242AC0
{
    unsigned long long nValue;
    Time_141242AC0() {}
};
inline unsigned long long operator+(unsigned long long n, const Time_141242AC0& t) { return n + t.nValue; }

struct Clock_141242AC0
{
    virtual void Slot0();
    virtual Time_141242AC0 Now();           // 0x08
};

// A clock kept in place, or (bit 0 set) a pointer to one kept elsewhere.
struct ClockHolder_141242AC0
{
    union
    {
        unsigned long long nWord;
        unsigned char nTag;
    };
    char aStorage[0x20];

    Clock_141242AC0* Get()
    {
        Clock_141242AC0* p = (Clock_141242AC0*)this;
        if (nTag & 1)
            p = (Clock_141242AC0*)(nWord & ~1ull);
        return p;
    }
};

struct Connection_141242AC0
{
    char pad0[0x128];
    bool bTimed;                            // 0x128
    char pad129[0x140 - 0x129];
    int nState;                             // 0x140
    char pad144[0x178 - 0x144];
    Record_1412439B0* pRecord;              // 0x178
    char pad180[0x200 - 0x180];
    char aReason[0x28];                     // 0x200
    ClockHolder_141242AC0 tClock;           // 0x228
    unsigned long long nFirstDelay;         // 0x250
    unsigned long long nSecondDelay;        // 0x258
    bool bDeadlinesSet;                     // 0x260
    char pad261[0x268 - 0x261];
    unsigned long long nFirstDeadline;      // 0x268
    unsigned long long nSecondDeadline;     // 0x270

    void Close();
};

// Closes: keeps the record's reason text, frees the record and, when timed, sets the two deadlines once.
// 0x0000000141242AC0
void Connection_141242AC0::Close()
{
    const char* pText = pRecord->pReason;
    char* pDst = aReason;
    sub_00000001400648B0(pDst, pText, pText[0] ? strlen(pText) : 0);
    nState = 1;
    if (Record_1412439B0* p = pRecord)
    {
        p->~Record_1412439B0();
        GetAllocator()->Free(p);
    }
    pRecord = nullptr;
    if (bTimed && !bDeadlinesSet)
    {
        Time_141242AC0 tNow = tClock.Get()->Now();
        nFirstDeadline = nFirstDelay + tNow;
        nSecondDeadline = nSecondDelay + tNow;
        bDeadlinesSet = true;
    }
}
