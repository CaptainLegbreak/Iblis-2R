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

// The visited objects.
struct Handler_1412D5250
{
    virtual ~Handler_1412D5250();
};

struct Node_1412D5250
{
    Node_1412D5250* pNext;                  // 0x00
    Handler_1412D5250* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1412D5250
{
    Node_1412D5250* pNode;
    Node_1412D5250** ppBucket;
    Node_1412D5250** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_1412D5250& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

// Marks the group as being visited while it lives.
struct VisitScope_1412D5250
{
    bool& bVisiting;

    VisitScope_1412D5250(bool& b) : bVisiting(b) { bVisiting = true; }
    ~VisitScope_1412D5250() { bVisiting = false; }
};

struct Group_1412D5250
{
    void* pVtbl;                            // 0x00
    Handler_1412D5250* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_1412D5250** ppBuckets;             // 0x18
    char aUnknown20[0x10];
    bool bVisiting;                         // 0x30
};

// The event's name. The function copies it and never reads it.
struct EventName_1412D5250
{
    const char* szName;
};

// Calls a member of the first handler and then of every handler in the map with the arguments, and times it.
// 0x00000001412D5250
void sub_00000001412D5250(Group_1412D5250* pThis, void (Handler_1412D5250::*pfnVisit)(void*, void*, void*), EventName_1412D5250 tName, void* const& pFirst, void* const& pSecond, void* const& pThird)
{
    EventName_1412D5250 tCopy = tName;
    Timer_141286450 tTimer;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, pSecond, pThird);
    VisitScope_1412D5250 tScope(pThis->bVisiting);
    if (pThis->ppBuckets)
    {
        Iterator_1412D5250 it;
        it.pNode = *pThis->ppBuckets;
        it.ppBucket = pThis->ppBuckets;
        it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
        // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
        if (it.pNode <= (Node_1412D5250*)0)
            it.SkipEmpty();
        while (it.pNode)
        {
            (it.pNode->pValue->*pfnVisit)(pFirst, pSecond, pThird);
            ++it;
        }
    }
}
