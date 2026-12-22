inline void* operator new(size_t, void* p) noexcept { return p; }
extern "C" int __iso_volatile_load32(const volatile int*);
extern "C" long _InterlockedCompareExchange(volatile long*, long, long);
struct Control_1406905C0 { void* pVtable; volatile long refs;
    bool TryAddRef();
};
inline bool Control_1406905C0::TryAddRef()
{
    long count = __iso_volatile_load32(reinterpret_cast<volatile int*>(&refs));
    while (count)
    {
        long old = _InterlockedCompareExchange(&refs, count + 1, count);
        if (old == count)
            return true;
        count = old;
    }
    return false;
}
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    char aUnknown10[0x18];
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Handle_1406905C0
{
    void* ptr;
    Control_1406905C0* control;
    Handle_1406905C0() = default;
    Handle_1406905C0(const Handle_1406905C0& src) : ptr(src.ptr), control(src.control)
    {
        if (control && !control->TryAddRef())
            ptr = nullptr;
    }
};
struct Copy_1406905C0
{
    String_140035890 tFirst;                // 0x00
    bool b28;                               // 0x28
    bool b29;                               // 0x29
    bool b2A;                               // 0x2A
    String_140035890 tSecond;               // 0x30
    union
    {
        Handle_1406905C0 tHandle;           // 0x58
    };
    bool bHandle;                           // 0x68
};

// Copy-constructs the two texts, the flags and, when it is set, the optional shared handle.
// 0x00000001406905C0
void sub_00000001406905C0(Copy_1406905C0* pThis, const Copy_1406905C0* pFrom)
{
    sub_000000014005CDA0(&pThis->tFirst, pFrom->tFirst.pData, pFrom->tFirst.nSize);
    pThis->b28 = pFrom->b28;
    pThis->b29 = pFrom->b29;
    pThis->b2A = pFrom->b2A;
    sub_000000014005CDA0(&pThis->tSecond, pFrom->tSecond.pData, pFrom->tSecond.nSize);
    pThis->bHandle = pFrom->bHandle;
    if (pThis->bHandle)
        new (&pThis->tHandle) Handle_1406905C0(pFrom->tHandle);
}
