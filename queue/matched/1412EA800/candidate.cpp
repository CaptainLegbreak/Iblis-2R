struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
union D2LargeIntegerStrc
{
    struct
    {
        unsigned int dwLowPart;
        unsigned int dwHighPart;
    };
    long long nQuadPart;
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

inline long long GetSystemTimeNanoseconds()
{
    D2FileTimeStrc tTime;
    g_0000000141C2D868(&tTime);
    D2LargeIntegerStrc tValue;
    tValue.dwHighPart = tTime.dwHighDateTime;
    tValue.dwLowPart = tTime.dwLowDateTime;
    return (tValue.nQuadPart - 116444736000000000ll) * 100;
}

// Measures how long an event's handlers take and logs a slow one when it goes out of scope.
struct Timer_141286450
{
    const char* szEvent;                    // 0x00
    unsigned int nStart;                    // 0x08: in milliseconds

    Timer_141286450() : szEvent(nullptr), nStart((unsigned int)(GetSystemTimeNanoseconds() / 1000000)) {}
    ~Timer_141286450();   // 0x0000000141286450
};

// The visited objects: slot 12 takes the arguments (called through its vcall thunk at 0x1412E3FD8).
struct C_1412E3FD8
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12(void* pFirst, void* pSecond, void* pThird, void* pFourth);
};

struct Node_1412EA800
{
    Node_1412EA800* pNext;                  // 0x00
    C_1412E3FD8* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1412EA800
{
    Node_1412EA800* pNode;
    Node_1412EA800** ppBucket;
    Node_1412EA800** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_1412EA800& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

// Marks the group as being visited while it lives.
struct VisitScope_1412EA800
{
    bool& bVisiting;

    VisitScope_1412EA800(bool& b) : bVisiting(b) { bVisiting = true; }
    ~VisitScope_1412EA800() { bVisiting = false; }
};

struct Group_1412EA800
{
    void* pVtbl;                            // 0x00
    C_1412E3FD8* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_1412EA800** ppBuckets;             // 0x18
    char aUnknown20[0x10];
    bool bVisiting;                         // 0x30
};

// Calls a member of the first handler and then of every handler in the map with the arguments, and times it.
__forceinline void CallAll_1412EA800(Group_1412EA800* pThis, void (C_1412E3FD8::*pfnVisit)(void*, void*, void*, void*), void* const& pFirst, void* const& pSecond, void* const& pThird, void* const& pFourth)
{
    Timer_141286450 tTimer;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, pSecond, pThird, pFourth);
    VisitScope_1412EA800 tScope(pThis->bVisiting);
    if (pThis->ppBuckets)
    {
        Iterator_1412EA800 it;
        it.pNode = *pThis->ppBuckets;
        it.ppBucket = pThis->ppBuckets;
        it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
        // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
        if (it.pNode <= (Node_1412EA800*)0)
            it.SkipEmpty();
        while (it.pNode)
        {
            (it.pNode->pValue->*pfnVisit)(pFirst, pSecond, pThird, pFourth);
            ++it;
        }
    }
}

// 0x00000001412EA800
void sub_00000001412EA800(Group_1412EA800* pThis, void* pFirst, void* pSecond, void* pThird, void* pFourth)
{
    CallAll_1412EA800(pThis, &C_1412E3FD8::Slot12, pFirst, pSecond, pThird, pFourth);
}
