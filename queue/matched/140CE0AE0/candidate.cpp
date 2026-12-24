extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416B5A70[];   // 0x00000001416B5A70

struct Vector_140CE0AE0
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
    void* pEnd;                             // 0x10
};
struct Bound_140CE0AE0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    Vector_140CE0AE0 tVector;                   // 0x10
    char unk0x28[0x30 - 0x28];
    int n30;                                // 0x30
};
struct Event140CE0AE0
{
    void** pVTable;                         // 0x00
    Bound_140CE0AE0 tBound;                     // 0x08
};

__forceinline void MoveVector_140CE0AE0(Vector_140CE0AE0* pTo, Vector_140CE0AE0* pFrom)
{
    pTo->pFirst = pFrom->pFirst;
    pFrom->pFirst = nullptr;
    pTo->pLast = pFrom->pLast;
    pTo->pEnd = pFrom->pEnd;
    pFrom->pLast = nullptr;
    pFrom->pEnd = nullptr;
}

__forceinline void MoveBound_140CE0AE0(Bound_140CE0AE0* pTo, Bound_140CE0AE0* pFrom)
{
    pTo->p00 = pFrom->p00;
    pTo->p08 = pFrom->p08;
    MoveVector_140CE0AE0(&pTo->tVector, &pFrom->tVector);
    pTo->n30 = pFrom->n30;
}

// Moves the callable into pWhere: copies two values, takes over the array (clearing the source) and copies an int, then sets the final vtable.
// 0x0000000140CE0AE0
Event140CE0AE0* sub_0000000140CE0AE0(Event140CE0AE0* pThis, Event140CE0AE0* pWhere)
{
    Bound_140CE0AE0* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    MoveBound_140CE0AE0(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001416B5A70;
    return pWhere;
}
