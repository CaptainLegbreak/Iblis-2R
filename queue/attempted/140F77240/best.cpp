extern const char g_00000001417B1AC0[];   // 0x00000001417B1AC0

struct Object_140F77240;
void sub_0000000140F76E60(Object_140F77240* pObject);   // 0x0000000140F76E60

struct Object_140F77240
{
    const void* pVtbl;                      // 0x00
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    short n14;                              // 0x14
    int n18;                                // 0x18
    char pad1C[0x1C];                       // 0x1C
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    void* p50;                              // 0x50
};

// 0x0000000140F77240
Object_140F77240* sub_0000000140F77240(Object_140F77240* pObject)
{
    if (pObject)
    {
        sub_0000000140F76E60(pObject);
        pObject->pVtbl = g_00000001417B1AC0;
        pObject->n08 = 0;
        pObject->n0C = 0;
        pObject->n18 = 0;
        pObject->n10 = 0;
        pObject->n14 = 0;
        pObject->p38 = 0;
        pObject->p40 = 0;
        pObject->p48 = 0;
        pObject->p50 = 0;
        return pObject;
    }

    return 0;
}
