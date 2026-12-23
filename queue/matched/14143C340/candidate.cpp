struct ICallable_14143C3F0
{
    virtual ~ICallable_14143C3F0();
    virtual bool Invoke(const unsigned long long*&& pValue);
};

struct Tagged_000000014143BBC0;
void sub_000000014143BBC0(Tagged_000000014143BBC0* pThis);   // 0x000000014143BBC0

extern void* g_0000000141812E48[];   // 0x0000000141812E48

struct Context_14143C4B0;

// What the callback captures: the check and the addresses of the two other arguments.
struct Capture_14143C340
{
    Context_14143C4B0* pThis;
    void** ppArg;
    unsigned char* pFlag;
};

struct InlineCallable_14143C340
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr
    Capture_14143C340 tCapture;

    __forceinline explicit InlineCallable_14143C340(const Capture_14143C340& tSource) : tCapture(tSource)
    {
        pVtbl = g_0000000141812E48;
    }
};

inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
// 0x28 bytes: a tag word and 0x20 bytes of inline storage, as bc::function lays them out.
struct Function_14143C3F0
{
    char aStorage[0x28];                    // 0x00: the inline callable, or the tagged heap pointer

    bool IsOnHeap() const { return (*(const unsigned char*)aStorage & 1) != 0; }

    __forceinline explicit Function_14143C3F0(const Capture_14143C340& tCapture)
    {
        new (aStorage) InlineCallable_14143C340(tCapture);
    }
    ICallable_14143C3F0* Get() { return IsOnHeap() ? (ICallable_14143C3F0*)(*(unsigned long long*)aStorage & ~1ull) : (ICallable_14143C3F0*)this; }
    __forceinline ~Function_14143C3F0()
    {
        if (ICallable_14143C3F0* pCallable = Get())
        {
            pCallable->~ICallable_14143C3F0();
            sub_000000014143BBC0((Tagged_000000014143BBC0*)this);
        }
    }
};

int sub_000000014143C3F0(Context_14143C4B0* pThis, Function_14143C3F0* pCallback);   // 0x000000014143C3F0

// Runs the check with a callback bound to this call's other two arguments.
// 0x000000014143C340
int sub_000000014143C340(Context_14143C4B0* pThis, void* pArg, unsigned char nFlag)
{
    Capture_14143C340 tCapture = { pThis, &pArg, &nFlag };
    Function_14143C3F0 tCallback(tCapture);
    return sub_000000014143C3F0(pThis, &tCallback);
}
