struct Member_1409D5430
{
    char a[0x10];
};

struct Data_1409D5430
{
    void* p00;                              // 0x00
    void* pObject;                          // 0x08
    void* pControl;                         // 0x10
    void* pOwned;                           // 0x18
    Member_1409D5430 member;                // 0x20
};

struct Object_1409D5430
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* pObject;                          // 0x10
    void* pControl;                         // 0x18
    void* pOwned;                           // 0x20
    Member_1409D5430 member;                // 0x28
};

extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const char g_0000000141762928[];   // 0x0000000141762928
void sub_00000001409B1BA0(Member_1409D5430* pThis, Member_1409D5430* pFrom);   // 0x00000001409B1BA0

// Constructor from a data block taken by move: the base keeps the first word, the shared pointer and the owned
// pointer are taken from the source (left empty), then the member is move-constructed and the final vtable set.
// 0x00000001409D5430
Object_1409D5430* sub_00000001409D5430(Object_1409D5430* pThis, Data_1409D5430* pFrom)
{
    pThis->pVtbl = (const char*)g_0000000141717B20;
    pThis->p08 = pFrom->p00;
    pThis->pObject = pFrom->pObject;
    pFrom->pObject = 0;
    pThis->pControl = pFrom->pControl;
    pFrom->pControl = 0;
    pThis->pOwned = 0;
    pThis->pOwned = pFrom->pOwned;
    pFrom->pOwned = 0;
    sub_00000001409B1BA0(&pThis->member, &pFrom->member);
    pThis->pVtbl = g_0000000141762928;
    return pThis;
}
