struct ICallable_1413AD560
{
    virtual ~ICallable_1413AD560();
    virtual bool Invoke(const unsigned long long*&& pValue);
};

struct Tagged_00000001409D64F0;
void sub_00000001409D64F0(Tagged_00000001409D64F0* pThis);   // 0x00000001409D64F0

extern void* g_0000000141725FA8[];   // 0x0000000141725FA8

struct Context_1413AD620;

// What the callback captures: the check and the addresses of the two other arguments.
struct Capture_1413AD4B0
{
    Context_1413AD620* pThis;
    void** ppArg;
    unsigned char* pFlag;
};

struct InlineCallable_1413AD4B0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr
    Capture_1413AD4B0 tCapture;

    __forceinline explicit InlineCallable_1413AD4B0(const Capture_1413AD4B0& tSource) : tCapture(tSource)
    {
        pVtbl = g_0000000141725FA8;
    }
};

inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
// 0x28 bytes: a tag word and 0x20 bytes of inline storage, as bc::function lays them out.
struct Function_1413AD560
{
    char aStorage[0x28];                    // 0x00: the inline callable, or the tagged heap pointer

    bool IsOnHeap() const { return (*(const unsigned char*)aStorage & 1) != 0; }

    __forceinline explicit Function_1413AD560(const Capture_1413AD4B0& tCapture)
    {
        new (aStorage) InlineCallable_1413AD4B0(tCapture);
    }
    ICallable_1413AD560* Get() { return IsOnHeap() ? (ICallable_1413AD560*)(*(unsigned long long*)aStorage & ~1ull) : (ICallable_1413AD560*)this; }
    __forceinline ~Function_1413AD560()
    {
        if (ICallable_1413AD560* pCallable = Get())
        {
            pCallable->~ICallable_1413AD560();
            sub_00000001409D64F0((Tagged_00000001409D64F0*)this);
        }
    }
};

int sub_00000001413AD560(Context_1413AD620* pThis, Function_1413AD560* pCallback);   // 0x00000001413AD560

// Runs the check with a callback bound to this call's other two arguments.
// 0x00000001413AD4B0
int sub_00000001413AD4B0(Context_1413AD620* pThis, void* pArg, unsigned char nFlag)
{
    Capture_1413AD4B0 tCapture = { pThis, &pArg, &nFlag };
    Function_1413AD560 tCallback(tCapture);
    return sub_00000001413AD560(pThis, &tCallback);
}
