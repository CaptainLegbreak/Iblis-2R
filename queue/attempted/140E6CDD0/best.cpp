#define ZERO pObject->tV.a = 0; pObject->tV.b = 0;
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50

extern const char g_00000001416C1538[];   // 0x00000001416C1538
extern const char g_00000001416C15D8[];   // 0x00000001416C15D8
extern const char g_00000001416C1498[];   // 0x00000001416C1498

inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct Object_140E6CDD0
{
    const void* pVtbl;                      // 0x00
    struct { bool a, b; } tV;                           // 0x08
    bool bFlag;                             // 0x0A
    char pad0B;
    int nFirst;                             // 0x0C
    int nSecond;                            // 0x10
};

inline Object_140E6CDD0* Construct(void* pMemory, const void* pVtbl)
{
    Object_140E6CDD0* pObject = (Object_140E6CDD0*)pMemory;
    pObject->pVtbl = pVtbl;
    pObject->nSecond = 6;
    pObject->nFirst = 4;
    pObject->bFlag = 0;
    pObject->tV.a = 0;
    pObject->tV.b = 0;
    return pObject;
}

// Creates one of three 0x18-byte object kinds by type (0, 1 or 2); null for any other type or when out of memory.
// 0x0000000140E6CDD0
Object_140E6CDD0* sub_0000000140E6CDD0(int nType)
{
    switch (nType)
    {
    case 0:
    {
        void* pMemory = Allocate(0x18, 8);
        if (pMemory)
{
        return Construct(pMemory, g_00000001416C1538);
    }
return nullptr;
}
    case 1:
    {
        void* pMemory = Allocate(0x18, 8);
        if (!pMemory)
            return nullptr;
        return Construct(pMemory, g_00000001416C15D8);
    }
    case 2:
    {
        void* pMemory = Allocate(0x18, 8);
        if (!pMemory)
            return nullptr;
        return Construct(pMemory, g_00000001416C1498);
    }
    }
    return nullptr;
}
