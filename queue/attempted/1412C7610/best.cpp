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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct Record_1412C8500
{
    char pad0[0x100];
    const char* pReason;                    // 0x100
    char pad108[0x240 - 0x108];

    ~Record_1412C8500();                    // 0x00000001412C8500
};

struct Time_1412C7610
{
    unsigned long long nValue;
    Time_1412C7610() {}
};
inline unsigned long long operator+(unsigned long long n, const Time_1412C7610& t) { return n + t.nValue; }

struct Clock_1412C7610
{
    virtual void Slot0();
    virtual Time_1412C7610 Now();           // 0x08
};

// A clock kept in place, or (bit 0 set) a pointer to one kept elsewhere.
struct ClockHolder_1412C7610
{
    union
    {
        unsigned long long nWord;
        unsigned char nTag;
    };
    char aStorage[0x20];

    Clock_1412C7610* Get()
    {
        Clock_1412C7610* p = (Clock_1412C7610*)this;
        if (nTag & 1)
            p = (Clock_1412C7610*)(nWord & ~1ull);
        return p;
    }
};

struct Connection_1412C7610
{
    char pad0[0x128];
    bool bTimed;                            // 0x128
    char pad129[0x140 - 0x129];
    int nState;                             // 0x140
    char pad144[0x178 - 0x144];
    Record_1412C8500* pRecord;              // 0x178
    char pad180[0x200 - 0x180];
    char aReason[0x28];                     // 0x200
    ClockHolder_1412C7610 tClock;           // 0x228
    unsigned long long nFirstDelay;         // 0x250
    unsigned long long nSecondDelay;        // 0x258
    bool bDeadlinesSet;                     // 0x260
    char pad261[0x268 - 0x261];
    unsigned long long nFirstDeadline;      // 0x268
    unsigned long long nSecondDeadline;     // 0x270

    void Close();
};

// Closes: keeps the record's reason text, frees the record and, when timed, sets the two deadlines once.
// 0x00000001412C7610
void Connection_1412C7610::Close()
{
    const char* pText = pRecord->pReason;
    char* pDst = aReason;
    sub_0000000140069E00(pDst, pText, pText[0] ? strlen(pText) : 0);
    nState = 1;
    if (Record_1412C8500* p = pRecord)
    {
        p->~Record_1412C8500();
        GetAllocator()->Free(p);
    }
    pRecord = nullptr;
    if (bTimed && !bDeadlinesSet)
    {
        Time_1412C7610 tNow = tClock.Get()->Now();
        nFirstDeadline = nFirstDelay + tNow;
        nSecondDeadline = nSecondDelay + tNow;
        bDeadlinesSet = true;
    }
}
