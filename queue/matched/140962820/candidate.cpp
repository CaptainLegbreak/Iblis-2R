struct Member_140962820
{
    char a[0x10];
};

struct Data_140962820
{
    void* p00;                              // 0x00
    void* pObject;                          // 0x08
    void* pControl;                         // 0x10
    void* pOwned;                           // 0x18
    Member_140962820 member;                // 0x20
};

struct Object_140962820
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* pObject;                          // 0x10
    void* pControl;                         // 0x18
    void* pOwned;                           // 0x20
    Member_140962820 member;                // 0x28
};

extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern const char g_0000000141675708[];   // 0x0000000141675708
void sub_000000014093EF50(Member_140962820* pThis, Member_140962820* pFrom);   // 0x000000014093EF50

// Constructor from a data block taken by move: the base keeps the first word, the shared pointer and the owned
// pointer are taken from the source (left empty), then the member is move-constructed and the final vtable set.
// 0x0000000140962820
Object_140962820* sub_0000000140962820(Object_140962820* pThis, Data_140962820* pFrom)
{
    pThis->pVtbl = (const char*)g_000000014162BCF0;
    pThis->p08 = pFrom->p00;
    pThis->pObject = pFrom->pObject;
    pFrom->pObject = 0;
    pThis->pControl = pFrom->pControl;
    pFrom->pControl = 0;
    pThis->pOwned = 0;
    pThis->pOwned = pFrom->pOwned;
    pFrom->pOwned = 0;
    sub_000000014093EF50(&pThis->member, &pFrom->member);
    pThis->pVtbl = g_0000000141675708;
    return pThis;
}
