typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called as the free hook's fallback with the hook's (pointer, flags) arguments

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

// The free hook as this unit calls it: the pointer only (the flags register is left as it is).
typedef void (*FreeOne_140EE5330)(void* pMemory);

inline void* Reallocate_140EE5330(void* pData, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                ((FreeOne_140EE5330)g_0000000141DE7278)(pData);
            else
                ((FreeOne_140EE5330)sub_00000001407E3030)(pData);
        }
        return 0;
    }
    return g_0000000141DE7260 ? g_0000000141DE7260(pData, nSize, 8, 0) : sub_00000001407E2E00(pData, nSize, 8, 0);
}

void sub_0000000140EE5450();   // 0x0000000140EE5450

// A registered callback: the object and the function that handles it.
struct Callback_140EE5330
{
    void* pObject;                          // 0x00
    void (*pfnHandler)();                   // 0x08
};

struct Registry_140EE5330
{
    char pad00[0x18];
    Callback_140EE5330* pData;              // 0x18
    unsigned int nCount;                    // 0x20
    unsigned int nCapacity;                 // 0x24
    char pad28[0x38 - 0x28];
    void* pTarget;                          // 0x38
    int nEnabled;                           // 0x40
};

// Registers pObject with the registry's callback list (growing it by half plus eight); false when the registry has no
// target or is disabled.
// 0x0000000140EE5330
bool sub_0000000140EE5330(void* pObject, Registry_140EE5330* pRegistry)
{
    if (!pRegistry->pTarget || !pRegistry->nEnabled)
        return false;
    return [&]() -> bool
    {
        unsigned int nCount = pRegistry->nCount;
        if (nCount >= pRegistry->nCapacity)
        {
            unsigned int nNeeded = nCount + 1;
            unsigned int nNew;
            if (!nNeeded)
            {
                nNew = nNeeded + 8;
            }
            else
            {
                nNew = nNeeded + 8 + nNeeded / 2;
                if (nNew < nNeeded)
                    return true;
            }
            unsigned long long nBytes = (unsigned long long)nNew * sizeof(Callback_140EE5330);
            if (!nBytes)
            {
                void* pOld = pRegistry->pData;
                if (!pOld)
                    return true;
                if (g_0000000141DE7278)
                {
                    ((FreeOne_140EE5330)g_0000000141DE7278)(pOld);
                    return true;
                }
                ((FreeOne_140EE5330)sub_00000001407E3030)(pOld);
                return true;
            }
            Callback_140EE5330* pData = (Callback_140EE5330*)(g_0000000141DE7260 ? g_0000000141DE7260(pRegistry->pData, nBytes, 8, 0) : sub_00000001407E2E00(pRegistry->pData, nBytes, 8, 0));
            if (!pData)
                return true;
            pRegistry->pData = pData;
            pRegistry->nCapacity = nNew;
        }
        pRegistry->nCount = nCount + 1;
        Callback_140EE5330* pEntry = &pRegistry->pData[nCount];
        if (pEntry)
        {
            pEntry->pObject = pObject;
            pEntry->pfnHandler = sub_0000000140EE5450;
        }
        return true;
    }();
}
