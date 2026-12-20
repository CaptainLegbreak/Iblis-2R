typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

extern const char g_00000001417AEBD0[];   // 0x00000001417AEBD0
extern const char g_00000001417AEB30[];   // 0x00000001417AEB30
extern const char g_00000001417AEA90[];   // 0x00000001417AEA90

inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Object_140EF1100
{
    const void* pVtbl;                      // 0x00
    short nValue;                           // 0x08
    char bFlag;                             // 0x0A
    char pad0B;
    int nFirst;                             // 0x0C
    int nSecond;                            // 0x10
};

inline Object_140EF1100* Construct(void* pMemory, const void* pVtbl)
{
    Object_140EF1100* pObject = (Object_140EF1100*)pMemory;
    pObject->pVtbl = pVtbl;
    pObject->nSecond = 6;
    pObject->nFirst = 4;
    pObject->bFlag = 0;
    pObject->nValue = 0;
    return pObject;
}

// Creates one of three 0x18-byte object kinds by type (0, 1 or 2); null for any other type or when out of memory.
// 0x0000000140EF1100
Object_140EF1100* sub_0000000140EF1100(int nType)
{
    switch (nType)
    {
    case 0:
    {
        void* pMemory = Allocate(0x18, 8);
        if (!pMemory)
            return nullptr;
        return Construct(pMemory, g_00000001417AEBD0);
    }
    case 1:
    {
        void* pMemory = Allocate(0x18, 8);
        if (!pMemory)
            return nullptr;
        return Construct(pMemory, g_00000001417AEB30);
    }
    case 2:
    {
        void* pMemory = Allocate(0x18, 8);
        if (!pMemory)
            return nullptr;
        return Construct(pMemory, g_00000001417AEA90);
    }
    }
    return nullptr;
}
