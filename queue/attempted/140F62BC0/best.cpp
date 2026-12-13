typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);

extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407E2F70

struct Object_140F62BC0
{
    const void* pVtbl;                      // 0x00
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    short w14;                              // 0x14
    int n18;                                // 0x18
    char _unk0x1C[0x38 - 0x1C];
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
};

void sub_0000000140F62900(Object_140F62BC0* pObject);   // 0x0000000140F62900
extern const char g_00000001417B0E30[];   // 0x00000001417B0E30

inline void* Alloc_140F62BC0(unsigned long long nSize)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, 8, 0);
    return sub_00000001407E2F70(nSize, 8, 0);
}

// Allocates a 0x50-byte object, runs the base constructor, clears the fields and sets the vtable.
// 0x0000000140F62BC0
Object_140F62BC0* sub_0000000140F62BC0()
{
    Object_140F62BC0* pObject = static_cast<Object_140F62BC0*>(Alloc_140F62BC0(0x50));
    if (!pObject)
        return nullptr;
    {
        sub_0000000140F62900(pObject);
        pObject->n08 = 0;
        pObject->n0C = 0;
        pObject->n18 = 0;
        pObject->p38 = nullptr;
        pObject->p40 = nullptr;
        pObject->p48 = nullptr;
        pObject->n10 = 0;
        pObject->w14 = 0;
        pObject->pVtbl = g_00000001417B0E30;
        return pObject;
    }
}
