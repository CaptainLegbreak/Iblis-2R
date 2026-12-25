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

// The visited objects: slot 10 takes the arguments (called through its vcall thunk at 0x1409E9B8C).
struct C_1409E9B8C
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
    virtual void Slot10(void* pFirst);
};

struct Node_1412D5710
{
    Node_1412D5710* pNext;                  // 0x00
    C_1409E9B8C* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1412D5710
{
    Node_1412D5710* pNode;
    Node_1412D5710** ppBucket;
    Node_1412D5710** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_1412D5710& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

// Marks the group as being visited while it lives.
struct VisitScope_1412D5710
{
    bool& bVisiting;

    VisitScope_1412D5710(bool& b) : bVisiting(b) { bVisiting = true; }
    ~VisitScope_1412D5710() { bVisiting = false; }
};

struct Group_1412D5710
{
    void* pVtbl;                            // 0x00
    C_1409E9B8C* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_1412D5710** ppBuckets;             // 0x18
    char aUnknown20[0x10];
    bool bVisiting;                         // 0x30
};

// Passes the arguments on to the first member and then to every value in the map, and times it.
// 0x00000001412D5710
void sub_00000001412D5710(Group_1412D5710* pThis, void* pFirst)
{
    void (C_1409E9B8C::*pfnVisit)(void*) = &C_1409E9B8C::Slot10;
    Timer_141286450 tTimer;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst);
    VisitScope_1412D5710 tScope(pThis->bVisiting);
    if (pThis->ppBuckets)
    {
        Iterator_1412D5710 it;
        it.pNode = *pThis->ppBuckets;
        it.ppBucket = pThis->ppBuckets;
        it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
        // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
        if (it.pNode <= (Node_1412D5710*)0)
            it.SkipEmpty();
        while (it.pNode)
        {
            (it.pNode->pValue->*pfnVisit)(pFirst);
            ++it;
        }
    }
}
