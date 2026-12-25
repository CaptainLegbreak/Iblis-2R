// Copy constructor: each base level installs its vtable and copies its own fields, then the list member is copied
// by its own copy constructor and the last field is copied.
extern const char g_00000001416AF7B0[];   // 0x00000001416AF7B0
extern const char g_00000001416AF840[];   // 0x00000001416AF840
extern const char g_00000001416AF728[];   // 0x00000001416AF728

struct List_140C9C660
{
    void* a[3];
};
void sub_0000000140C9C780(List_140C9C660* pThis, const List_140C9C660* pOther);   // 0x0000000140C9C780

struct Object_140C9C660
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
    List_140C9C660 tList;            // 0x48
    void* p60;                       // 0x60
};

// 0x0000000140C9C660
Object_140C9C660* sub_0000000140C9C660(Object_140C9C660* pThis, const Object_140C9C660* pOther)
{
    pThis->pVtbl = g_00000001416AF7B0;
    pThis->b08 = pOther->b08;
    pThis->p10 = pOther->p10;
    pThis->p18 = pOther->p18;
    pThis->p20 = pOther->p20;
    pThis->b28 = pOther->b28;
    pThis->p30 = pOther->p30;
    pThis->p38 = pOther->p38;
    pThis->pVtbl = g_00000001416AF840;
    pThis->b40 = pOther->b40;
    pThis->pVtbl = g_00000001416AF728;
    sub_0000000140C9C780(&pThis->tList, &pOther->tList);
    pThis->p60 = pOther->p60;
    return pThis;
}
