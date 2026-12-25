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

// The visited objects: slot 9 takes the arguments (called through its vcall thunk at 0x140EE5BE8).
struct C_140EE5BE8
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
    virtual void Slot9(void* pFirst, void* pSecond, void* pThird);
};

struct Node_1412D3F90
{
    Node_1412D3F90* pNext;                  // 0x00
    C_140EE5BE8* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1412D3F90
{
    Node_1412D3F90* pNode;
    Node_1412D3F90** ppBucket;
    Node_1412D3F90** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_1412D3F90& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

// Marks the group as being visited while it lives.
struct VisitScope_1412D3F90
{
    bool& bVisiting;

    VisitScope_1412D3F90(bool& b) : bVisiting(b) { bVisiting = true; }
    ~VisitScope_1412D3F90() { bVisiting = false; }
};

struct Group_1412D3F90
{
    void* pVtbl;                            // 0x00
    C_140EE5BE8* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_1412D3F90** ppBuckets;             // 0x18
    char aUnknown20[0x10];
    bool bVisiting;                         // 0x30
};

// Calls a member of the first handler and then of every handler in the map with the arguments, and times it.
__forceinline void CallAll_1412D3F90(Group_1412D3F90* pThis, void (C_140EE5BE8::*pfnVisit)(void*, void*, void*), void* const& pFirst, void* const& pSecond, void* const& pThird)
{
    Timer_141286450 tTimer;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, pSecond, pThird);
    VisitScope_1412D3F90 tScope(pThis->bVisiting);
    if (pThis->ppBuckets)
    {
        Iterator_1412D3F90 it;
        it.pNode = *pThis->ppBuckets;
        it.ppBucket = pThis->ppBuckets;
        it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
        // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
        if (it.pNode <= (Node_1412D3F90*)0)
            it.SkipEmpty();
        while (it.pNode)
        {
            (it.pNode->pValue->*pfnVisit)(pFirst, pSecond, pThird);
            ++it;
        }
    }
}

// 0x00000001412D3F90
void sub_00000001412D3F90(Group_1412D3F90* pThis, void* pFirst, void* pSecond, void* pThird)
{
    CallAll_1412D3F90(pThis, &C_140EE5BE8::Slot9, pFirst, pSecond, pThird);
}
