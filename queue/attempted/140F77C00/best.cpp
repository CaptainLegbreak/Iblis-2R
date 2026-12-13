typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

struct Object_0000000140F77C00
{
    const void* pVtbl;                      // 0x00
    int n08;                                // 0x08
    float f0C;                              // 0x0C
    int n10;                                // 0x10
    short n14;                              // 0x14
    int n18;                                // 0x18
    char unk0x1C[0x38 - 0x1C];
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    void* p60;                              // 0x60
};

extern const char g_00000001417B1B50[];   // 0x00000001417B1B50
void sub_0000000140F778D0(Object_0000000140F77C00* pThis);   // 0x0000000140F778D0

// Allocates a 0x68-byte object, runs the base constructor and clears its fields.
// 0x0000000140F77C00
Object_0000000140F77C00* sub_0000000140F77C00()
{
    Object_0000000140F77C00* pObject;
    if (g_0000000141DE7268)
        pObject = (Object_0000000140F77C00*)g_0000000141DE7268(0x68, 8, 0);
    else
        pObject = (Object_0000000140F77C00*)sub_00000001407E2F70(0x68, 8, 0);
    if (!pObject)
        return nullptr;
    sub_0000000140F778D0(pObject);
    pObject->n08 = 0;
    pObject->f0C = 0.0f;
    pObject->n18 = 0;
    pObject->n10 = 0;
    pObject->n14 = 0;
    pObject->p38 = nullptr;
    pObject->p40 = nullptr;
    pObject->p48 = nullptr;
    pObject->p50 = nullptr;
    pObject->p58 = nullptr;
    pObject->p60 = nullptr;
    pObject->pVtbl = g_00000001417B1B50;
    return pObject;
}
