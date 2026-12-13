extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF550[];   // 0x00000001417BF550

void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0

struct Object_14111C020
{
    unsigned long long nValue;      // 0x00
    char aUnknown08[0x20];          // 0x08
    int nExtra;                     // 0x28

    void CopyFrom(const Object_14111C020& tOther)
    {
        nValue = 1;
        sub_00000001400781C0(&nValue, &tOther.nValue);
        nExtra = tOther.nExtra;
    }
};

struct Callable_14111C020
{
    void** pVtbl;                   // 0x00
    Object_14111C020 tObject;              // 0x08
};

// 0x000000014111C020
Callable_14111C020* sub_000000014111C020(const Callable_14111C020* pThis, Callable_14111C020* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tObject.CopyFrom(pThis->tObject);
    pWhere->pVtbl = g_00000001417BF550;
    return pWhere;
}
