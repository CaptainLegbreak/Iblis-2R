union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The callable a slot holds, inline or on the heap.
struct ICallable_1412F2100
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(unsigned int&& nValue);
};

inline ICallable_1412F2100* GetHeld(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (ICallable_1412F2100*)(pTagged->nValue & ~1ull) : (ICallable_1412F2100*)pTagged;
}

inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    ICallable_1412F2100* pHeld = GetHeld(pTagged);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
    }
}

struct Array_1412F2100
{
    unsigned int* pData;                    // 0x00
    unsigned long long nSize;               // 0x08

    unsigned int* begin() const { return pData; }
    unsigned int* end() const { return pData + nSize; }
};

struct Session_1412F2100
{
    char aUnk00[8];
    Tagged14005F1C0 tCallback;              // 0x08
    char aUnk10[0x118 - 0x10];
    Array_1412F2100 aSamples;               // 0x118
};

struct Request_1412F2100
{
    Session_1412F2100* pSession;            // 0x00
    char aUnk08[0x18];
    Tagged14005F1C0 tCallback;              // 0x20
};

inline unsigned int Average(const Array_1412F2100& aValues)
{
    unsigned int nSum = 0;
    if (aValues.nSize)
    {
        for (unsigned int nValue : aValues)
            nSum += nValue;
        return nSum / (unsigned int)aValues.nSize;
    }
    return nSum;
}

// Drops the session's callback and gives the request's callback the average of the samples.
// 0x00000001412F2100
void sub_00000001412F2100(Request_1412F2100* pRequest)
{
    DestroyHeld(&pRequest->pSession->tCallback);
    ICallable_1412F2100* pHeld = GetHeld(&pRequest->tCallback);
    if (pHeld)
        GetHeld(&pRequest->tCallback)->Invoke(Average(pRequest->pSession->aSamples));
}
