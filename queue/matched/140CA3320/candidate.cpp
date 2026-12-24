struct Entry_0000000140CA3320
{
    char pad0[8];
    unsigned char nType;
    char pad9[0x4F];
};

class Callable_0000000140CA3320
{
public:
    virtual void Destroy(bool bFree) = 0;
    virtual void Invoke(Entry_0000000140CA3320* pEntry) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A small-buffer callable taken by value: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_0000000140CA3320
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;

    Callable_0000000140CA3320* Target()
    {
        return (*reinterpret_cast<unsigned char*>(this) & 1) ? (Callable_0000000140CA3320*)(nWord & ~1ull) : (Callable_0000000140CA3320*)this;
    }
    void operator()(Entry_0000000140CA3320* pEntry) { Target()->Invoke(pEntry); }
    ~Function_0000000140CA3320()
    {
        Callable_0000000140CA3320* pTarget = Target();
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct List_0000000140CA3320
{
    char pad0[0x48];
    Entry_0000000140CA3320* pEntries;
    long long nCount;
};

// Calls the callback on every entry whose type is not 3; the callback is destroyed on return.
// 0x0000000140CA3320
void sub_0000000140CA3320(List_0000000140CA3320* pThis, Function_0000000140CA3320 fnVisit)
{
    Entry_0000000140CA3320* pEnd = pThis->pEntries + pThis->nCount;
    for (Entry_0000000140CA3320* pEntry = pThis->pEntries; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nType != 3)
            fnVisit(pEntry);
    }
}
