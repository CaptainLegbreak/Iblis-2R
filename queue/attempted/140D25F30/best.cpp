struct Entry_0000000140D25F30
{
    char pad0[8];
    unsigned char nType;
    char pad9[0x4F];
};

class Callable_0000000140D25F30
{
public:
    virtual void Destroy(bool bFree) = 0;
    virtual void Invoke(Entry_0000000140D25F30* pEntry) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A small-buffer callable taken by value: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_0000000140D25F30
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;

    Callable_0000000140D25F30* Target()
    {
        return (*reinterpret_cast<unsigned char*>(this) & 1) ? (Callable_0000000140D25F30*)(nWord & ~1ull) : (Callable_0000000140D25F30*)this;
    }
    void operator()(Entry_0000000140D25F30* pEntry) { Target()->Invoke(pEntry); }
    ~Function_0000000140D25F30()
    {
        Callable_0000000140D25F30* pTarget = Target();
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct List_0000000140D25F30
{
    char pad0[0x48];
    Entry_0000000140D25F30* pEntries;
    long long nCount;
};

// Calls the callback on every entry whose type is not 3; the callback is destroyed on return.
// 0x0000000140D25F30
void sub_0000000140D25F30(List_0000000140D25F30* pThis, Function_0000000140D25F30 fnVisit)
{
    Entry_0000000140D25F30* pEnd = pThis->pEntries + pThis->nCount;
    for (Entry_0000000140D25F30* pEntry = pThis->pEntries; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nType != 3)
            fnVisit(pEntry);
    }
}
