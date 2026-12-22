typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_0000000140F77C00
{
    const void* pVtbl;          // 0x00
    long volatile nRefs;        // 0x08
    long volatile nWeakRefs;    // 0x0C
    int n10;                    // 0x10
    short n14;                  // 0x14
    int n18;                    // 0x18
    char tBase[0x38 - 0x1C];
    void* p38;                  // 0x38
    void* p40;                  // 0x40
    void* p48;                  // 0x48
    void* p50;                  // 0x50
    void* p58;                  // 0x58
    void* p60;                  // 0x60
};

void sub_0000000140F778D0(Object_0000000140F77C00* pObject);   // 0x0000000140F778D0
// iblis: differs builds the base part of the object it is given
extern const char g_00000001417B1B50[];   // 0x00000001417B1B50

// Allocates the object through the installed hook, or the default allocator, and builds it.
// 0x0000000140F77C00
Object_0000000140F77C00* sub_0000000140F77C00()
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> Object_0000000140F77C00*
    {
            Object_0000000140F77C00* pObject = (Object_0000000140F77C00*)(g_0000000141DE7268 ? g_0000000141DE7268(0x68, 8, 0) : sub_00000001407E2F70(0x68, 8, 0));
            if (pObject)
            {
            sub_0000000140F778D0(pObject);
            pObject->nRefs = 0;
            pObject->nWeakRefs = 0;
            pObject->n18 = 0;
            pObject->n10 = 0;
            pObject->n14 = 0;
            pObject->p38 = 0;
            pObject->pVtbl = g_00000001417B1B50;
            pObject->p40 = 0;
            pObject->p48 = 0;
            pObject->p50 = 0;
            pObject->p58 = 0;
            pObject->p60 = 0;
            return pObject;
            }
            return nullptr;
    }();
}
