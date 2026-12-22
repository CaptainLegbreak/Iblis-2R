union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The callable a slot holds, inline or on the heap.
struct ICallable_141380950
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(unsigned int&& nValue);
};

inline ICallable_141380950* GetHeld(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (ICallable_141380950*)(pTagged->nValue & ~1ull) : (ICallable_141380950*)pTagged;
}

inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    ICallable_141380950* pHeld = GetHeld(pTagged);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

struct Array_141380950
{
    unsigned int* pData;                    // 0x00
    unsigned long long nSize;               // 0x08

    unsigned int* begin() const { return pData; }
    unsigned int* end() const { return pData + nSize; }
};

struct Session_141380950
{
    char aUnk00[8];
    Tagged14005F1C0 tCallback;              // 0x08
    char aUnk10[0x118 - 0x10];
    Array_141380950 aSamples;               // 0x118
};

struct Request_141380950
{
    Session_141380950* pSession;            // 0x00
    char aUnk08[0x18];
    Tagged14005F1C0 tCallback;              // 0x20
};

inline unsigned int Average(const Array_141380950& aValues)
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
// 0x0000000141380950
void sub_0000000141380950(Request_141380950* pRequest)
{
    DestroyHeld(&pRequest->pSession->tCallback);
    ICallable_141380950* pHeld = GetHeld(&pRequest->tCallback);
    if (pHeld)
        GetHeld(&pRequest->tCallback)->Invoke(Average(pRequest->pSession->aSamples));
}
