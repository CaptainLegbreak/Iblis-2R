typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_0000000140EF2F10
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
    char pad58[0x60 - 0x58];
};

void sub_0000000140EF2B30(Object_0000000140EF2F10* pObject);   // 0x0000000140EF2B30
// iblis: differs builds the base part of the object it is given
extern const char g_00000001416C44C0[];   // 0x00000001416C44C0

// Builds the object in the memory it is given; null stays null.
// 0x0000000140EF2F10
Object_0000000140EF2F10* sub_0000000140EF2F10(Object_0000000140EF2F10* pMemory)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> Object_0000000140EF2F10*
    {
        Object_0000000140EF2F10* pObject = pMemory;
        if (pObject)
        {
            sub_0000000140EF2B30(pObject);
            pObject->nRefs = 0;
            pObject->nWeakRefs = 0;
            pObject->n18 = 0;
            pObject->n10 = 0;
            pObject->n14 = 0;
            pObject->p38 = 0;
            pObject->pVtbl = g_00000001416C44C0;
            pObject->p40 = 0;
            pObject->p48 = 0;
            pObject->p50 = 0;
            return pObject;
        }
        return nullptr;
    }();
}
