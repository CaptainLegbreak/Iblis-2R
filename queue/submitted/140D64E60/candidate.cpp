extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417A2FE0[];   // 0x00000001417A2FE0

struct Vector_140D64E60
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
    void* pEnd;                             // 0x10
};
struct Bound_140D64E60
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    Vector_140D64E60 tVector;                   // 0x10
    char unk0x28[0x30 - 0x28];
    int n30;                                // 0x30
};
struct Event140D64E60
{
    void** pVTable;                         // 0x00
    Bound_140D64E60 tBound;                     // 0x08
};

__forceinline void MoveVector_140D64E60(Vector_140D64E60* pTo, Vector_140D64E60* pFrom)
{
    pTo->pFirst = pFrom->pFirst;
    pFrom->pFirst = nullptr;
    pTo->pLast = pFrom->pLast;
    pTo->pEnd = pFrom->pEnd;
    pFrom->pLast = nullptr;
    pFrom->pEnd = nullptr;
}

__forceinline void MoveBound_140D64E60(Bound_140D64E60* pTo, Bound_140D64E60* pFrom)
{
    pTo->p00 = pFrom->p00;
    pTo->p08 = pFrom->p08;
    MoveVector_140D64E60(&pTo->tVector, &pFrom->tVector);
    pTo->n30 = pFrom->n30;
}

// Moves the callable into pWhere: copies two values, takes over the array (clearing the source) and copies an int, then sets the final vtable.
// 0x0000000140D64E60
Event140D64E60* sub_0000000140D64E60(Event140D64E60* pThis, Event140D64E60* pWhere)
{
    Bound_140D64E60* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    MoveBound_140D64E60(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001417A2FE0;
    return pWhere;
}
