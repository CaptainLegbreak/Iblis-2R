void sub_00000001407DBB70(void* pObject);   // 0x00000001407DBB70

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

unsigned long long* sub_00000001407E2490(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001407E2490
// iblis: differs it returns pTo; the callers seen so far ignore it

struct IPayload_1407E1FB0
{
    virtual void Destroy(int nFlags);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1407E1FB0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x100];                   // 0x08

    IPayload_1407E1FB0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_1407E1FB0*)(nValue & ~1ull) : (IPayload_1407E1FB0*)this;
    }
    __forceinline void Reset()
    {
        if (IPayload_1407E1FB0* pObject = Get())
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    __forceinline Function_1407E1FB0& operator=(Function_1407E1FB0&& tOther)
    {
        Reset();
        sub_00000001407E2490(&nValue, &tOther.nValue);
        return *this;
    }
};

// A 0x110-byte entry: a counted reference released with 0x1407DBB70, then a callable.
struct Entry_1407E1FB0
{
    void* pObject;                          // 0x00
    Function_1407E1FB0 tCallable;           // 0x08

    __forceinline Entry_1407E1FB0& operator=(Entry_1407E1FB0&& tOther)
    {
        if (pObject)
            sub_00000001407DBB70(pObject);
        pObject = tOther.pObject;
        tOther.pObject = nullptr;
        tCallable = static_cast<Function_1407E1FB0&&>(tOther.tCallable);
        return *this;
    }
};

// Moves [pFirst, pLast) onto pDest (std::move) and returns the end of the moved range.
// 0x00000001407E1FB0
Entry_1407E1FB0* sub_00000001407E1FB0(Entry_1407E1FB0* pFirst, Entry_1407E1FB0* pLast, Entry_1407E1FB0* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        *pDest = static_cast<Entry_1407E1FB0&&>(*pFirst);
    return pDest;
}
