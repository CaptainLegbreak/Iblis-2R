// Copy constructor: each base level installs its vtable and copies its own fields, then the list member is copied
// by its own copy constructor and the last field is copied.
extern const char g_000000014179CD28[];   // 0x000000014179CD28
extern const char g_000000014179CEF8[];   // 0x000000014179CEF8
extern const char g_000000014179CC90[];   // 0x000000014179CC90

struct List_140D1F270
{
    void* a[3];
};
void sub_0000000140D1F390(List_140D1F270* pThis, const List_140D1F270* pOther);   // 0x0000000140D1F390

struct Object_140D1F270
{
    const void* volatile pVtbl;      // 0x00
    bool b08;                        // 0x08
    void* p10;                       // 0x10
    void* p18;                       // 0x18
    void* p20;                       // 0x20
    bool b28;                        // 0x28
    void* p30;                       // 0x30
    void* p38;                       // 0x38
    bool b40;                        // 0x40
    List_140D1F270 tList;            // 0x48
    void* p60;                       // 0x60
};

// 0x0000000140D1F270
Object_140D1F270* sub_0000000140D1F270(Object_140D1F270* pThis, const Object_140D1F270* pOther)
{
    pThis->pVtbl = g_000000014179CD28;
    pThis->b08 = pOther->b08;
    pThis->p10 = pOther->p10;
    pThis->p18 = pOther->p18;
    pThis->p20 = pOther->p20;
    pThis->b28 = pOther->b28;
    pThis->p30 = pOther->p30;
    pThis->p38 = pOther->p38;
    pThis->pVtbl = g_000000014179CEF8;
    pThis->b40 = pOther->b40;
    pThis->pVtbl = g_000000014179CC90;
    sub_0000000140D1F390(&pThis->tList, &pOther->tList);
    pThis->p60 = pOther->p60;
    return pThis;
}
