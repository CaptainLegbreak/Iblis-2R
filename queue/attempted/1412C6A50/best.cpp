extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" long long _InterlockedExchangeAdd64(long long volatile* pAddend, long long nValue);
#pragma intrinsic(_InterlockedExchangeAdd64)

typedef unsigned int uint32_t;

struct D2FileTimeStrc
{
    uint32_t dwLowDateTime;                 // 0x00
    uint32_t dwHighDateTime;                // 0x04
};

typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

union LargeTime_141298CD0
{
    struct
    {
        uint32_t nLow;
        uint32_t nHigh;
    };
    long long nQuad;
};

struct sub_0000000141298F50_List
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
    void* pAllocator;
};

void sub_0000000141299930(volatile long long* pTarget, sub_0000000141298F50_List* pList, int nCount);   // 0x0000000141299930

struct State_141298CD0
{
    char unk0x000[0xA8];
    unsigned int nFlags;                    // 0xA8
    int nStartTime;                         // 0xAC
    int nIndex;                             // 0xB0
    char unk0xB4[4];
    sub_0000000141298F50_List tList;        // 0xB8
    char unk0xD8[0x120 - 0xD8];
    int nCount;                             // 0x120
    char unk0x124[0x180 - 0x124];
    volatile long long nGeneration;         // 0x180
};

struct Handle_141298CD0
{
    State_141298CD0* pState;

    // Like Restart (0x141298CD0), but steps the generation back, atomically.
    void Decrement()
    {
        if (pState && (bool)((pState->nFlags >> 4) & 1) && g_0000000141DCE268)
            GetCurrentThreadId();
        _InterlockedExchangeAdd64(&pState->nGeneration, -1);
        pState->nIndex = -1;
        D2FileTimeStrc tFileTime; if ((int)(long long)(pState)) { _ReadWriteBarrier(); }
        g_0000000141C2D868(&tFileTime);
        LargeTime_141298CD0 tTime;
        tTime.nHigh = tFileTime.dwHighDateTime;
        tTime.nLow = tFileTime.dwLowDateTime;
        // File time is in 100 ns steps from 1601; the epoch offset times 100 wraps in 64 bits, as the original computes it.
        pState->nStartTime = (int)((tTime.nQuad * 100 - (long long)(116444736000000000ull * 100)) / 1000000000);
        sub_0000000141299930(&pState->nGeneration, &pState->tList, pState->nCount);
    }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The callable a slot holds, inline or on the heap.
struct ICallable_1412C6A50
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke();
};

inline ICallable_1412C6A50* GetHeld(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (ICallable_1412C6A50*)(pTagged->nValue & ~1ull) : (ICallable_1412C6A50*)pTagged;
}

inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    ICallable_1412C6A50* pHeld = GetHeld(pTagged);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
    }
}

struct String_1412C6A50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    ~String_1412C6A50()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Slot_1412C6A50
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aUnk08[0x20];

    ~Slot_1412C6A50() { DestroyHeld(&tTagged); }
};

struct Request_1412C6A50
{
    char aUnk00[0x10];
    String_1412C6A50 tName;                 // 0x10
    Slot_1412C6A50 tFirst;                  // 0x38
    Slot_1412C6A50 tSecond;                 // 0x60
    Handle_141298CD0* pActive;              // 0x88

    ~Request_1412C6A50();
};

// Takes the request off the count of active ones, then destroys its two callbacks and its name.
// 0x00000001412C6A50
Request_1412C6A50::~Request_1412C6A50()
{
    pActive->Decrement();
}
