void sub_000000014084CCB0(void* pObject);   // 0x000000014084CCB0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

unsigned long long* sub_0000000140853640(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x0000000140853640
// iblis: differs it returns pTo; the callers seen so far ignore it

struct IPayload_140853160
{
    virtual void Destroy(int nFlags);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_140853160
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x100];                   // 0x08

    IPayload_140853160* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_140853160*)(nValue & ~1ull) : (IPayload_140853160*)this;
    }
    __forceinline void Reset()
    {
        if (IPayload_140853160* pObject = Get())
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    __forceinline Function_140853160& operator=(Function_140853160&& tOther)
    {
        Reset();
        sub_0000000140853640(&nValue, &tOther.nValue);
        return *this;
    }
};

// A 0x110-byte entry: a counted reference released with 0x14084CCB0, then a callable.
struct Entry_140853160
{
    void* pObject;                          // 0x00
    Function_140853160 tCallable;           // 0x08

    __forceinline Entry_140853160& operator=(Entry_140853160&& tOther)
    {
        if (pObject)
            sub_000000014084CCB0(pObject);
        pObject = tOther.pObject;
        tOther.pObject = nullptr;
        tCallable = static_cast<Function_140853160&&>(tOther.tCallable);
        return *this;
    }
};

// Moves [pFirst, pLast) onto pDest (std::move) and returns the end of the moved range.
// 0x0000000140853160
Entry_140853160* sub_0000000140853160(Entry_140853160* pFirst, Entry_140853160* pLast, Entry_140853160* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        *pDest = static_cast<Entry_140853160&&>(*pFirst);
    return pDest;
}
