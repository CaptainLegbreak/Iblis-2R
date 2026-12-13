// The virtual copy of a callable whose capture is an object copied by its own copy helper, followed by a value.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141802570[];   // 0x0000000141802570

void* sub_000000014008D6F0(void* pDest, const void* pSource);   // 0x000000014008D6F0

struct Capture_00000001413924E0
{
    char tObject[0x28];
    void* pValue;   // 0x28

    Capture_00000001413924E0(const Capture_00000001413924E0& tOther)
    {
        sub_000000014008D6F0(tObject, tOther.tObject);
        pValue = tOther.pValue;
    }
};

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Callable_00000001413924E0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture_00000001413924E0 tCapture;   // 0x08
};

// 0x00000001413924E0
Callable_00000001413924E0* sub_00000001413924E0(const Callable_00000001413924E0* pThis, Callable_00000001413924E0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCapture) Capture_00000001413924E0(pThis->tCapture);
    pWhere->pVtbl = g_0000000141802570;
    return pWhere;
}
