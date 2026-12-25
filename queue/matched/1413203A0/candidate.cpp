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

// The visited objects: slot 2 takes the arguments (called through its vcall thunk at 0x1404ABB14).
struct C_1404ABB14
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* pFirst, void* pSecond, void* pThird);
};

struct Node_1413203A0
{
    Node_1413203A0* pNext;                  // 0x00
    C_1404ABB14* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1413203A0
{
    Node_1413203A0* pNode;
    Node_1413203A0** ppBucket;
    Node_1413203A0** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_1413203A0& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

// Marks the group as being visited while it lives.
struct VisitScope_1413203A0
{
    bool& bVisiting;

    VisitScope_1413203A0(bool& b) : bVisiting(b) { bVisiting = true; }
    ~VisitScope_1413203A0() { bVisiting = false; }
};

// The handlers by their number.
struct Map_1413203A0
{
    unsigned long long nBuckets;            // 0x00
    Node_1413203A0** ppBuckets;             // 0x08
    char aUnknown10[0x10];                  // 0x10

    __forceinline Iterator_1413203A0 begin()
    {
        Iterator_1413203A0 it;
        if (!ppBuckets)
        {
            it.pNode = nullptr;
            it.ppBucket = ppBuckets + nBuckets;
            it.ppEnd = ppBuckets + nBuckets;
            return it;
        }
        it.pNode = *ppBuckets;
        it.ppBucket = ppBuckets;
        it.ppEnd = ppBuckets + nBuckets;
        // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
        if (it.pNode <= (Node_1413203A0*)0)
            it.SkipEmpty();
        return it;
    }
};
struct Listeners_1413203A0
{
    C_1404ABB14* pFirstListener;            // 0x00
    Map_1413203A0 tHandlers;                // 0x08
    bool bVisiting;                         // 0x28

    // Calls a member of the first handler and then of every handler in the map with the arguments, and times it.
    __forceinline void CallAll(void (C_1404ABB14::*pfnVisit)(void*, void*, void*), void* const& pFirst, void* const& pSecond, void* const& pThird)
    {
        Timer_141286450 tTimer;
        if (pFirstListener)
            (pFirstListener->*pfnVisit)(pFirst, pSecond, pThird);
        VisitScope_1413203A0 tScope(bVisiting);
        for (Iterator_1413203A0 it = tHandlers.begin(); it.pNode; ++it)
            (it.pNode->pValue->*pfnVisit)(pFirst, pSecond, pThird);
    }
};
struct Group_1413203A0
{
    void* pVtbl;                            // 0x00
    Listeners_1413203A0 tListeners;         // 0x08
};

// 0x00000001413203A0
void sub_00000001413203A0(Group_1413203A0* pThis, void* pFirst, void* pSecond, void* pThird)
{
    pThis->tListeners.CallAll(&C_1404ABB14::Slot2, pFirst, pSecond, pThird);
}
