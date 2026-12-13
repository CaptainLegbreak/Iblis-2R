extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF550[];   // 0x00000001417BF550

void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Object_14111BFC0
{
    unsigned long long nValue;      // 0x00
    char aUnknown08[0x20];          // 0x08
    int nExtra;                     // 0x28

    void CopyFrom(const Object_14111BFC0& tOther)
    {
        nValue = 1;
        sub_000000014008F8C0(&nValue, &tOther.nValue);
        nExtra = tOther.nExtra;
    }
};

struct Callable_14111BFC0
{
    void** pVtbl;                   // 0x00
    Object_14111BFC0 tObject;              // 0x08
};

// 0x000000014111BFC0
Callable_14111BFC0* sub_000000014111BFC0(const Callable_14111BFC0* pThis, Callable_14111BFC0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tObject.CopyFrom(pThis->tObject);
    pWhere->pVtbl = g_00000001417BF550;
    return pWhere;
}
