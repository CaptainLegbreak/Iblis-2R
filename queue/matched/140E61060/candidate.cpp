typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called as the free hook's fallback with the hook's (pointer, flags) arguments

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

// The free hook as this unit calls it: the pointer only (the flags register is left as it is).
typedef void (*FreeOne_140E61060)(void* pMemory);

inline void* Reallocate_140E61060(void* pData, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                ((FreeOne_140E61060)g_0000000141CF8068)(pData);
            else
                ((FreeOne_140E61060)sub_0000000140771F10)(pData);
        }
        return 0;
    }
    return g_0000000141CF8050 ? g_0000000141CF8050(pData, nSize, 8, 0) : sub_0000000140771CE0(pData, nSize, 8, 0);
}

void sub_0000000140E61180();   // 0x0000000140E61180

// A registered callback: the object and the function that handles it.
struct Callback_140E61060
{
    void* pObject;                          // 0x00
    void (*pfnHandler)();                   // 0x08
};

struct Registry_140E61060
{
    char pad00[0x18];
    Callback_140E61060* pData;              // 0x18
    unsigned int nCount;                    // 0x20
    unsigned int nCapacity;                 // 0x24
    char pad28[0x38 - 0x28];
    void* pTarget;                          // 0x38
    int nEnabled;                           // 0x40
};

// Registers pObject with the registry's callback list (growing it by half plus eight); false when the registry has no
// target or is disabled.
// 0x0000000140E61060
bool sub_0000000140E61060(void* pObject, Registry_140E61060* pRegistry)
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
            unsigned long long nBytes = (unsigned long long)nNew * sizeof(Callback_140E61060);
            if (!nBytes)
            {
                void* pOld = pRegistry->pData;
                if (!pOld)
                    return true;
                if (g_0000000141CF8068)
                {
                    ((FreeOne_140E61060)g_0000000141CF8068)(pOld);
                    return true;
                }
                ((FreeOne_140E61060)sub_0000000140771F10)(pOld);
                return true;
            }
            Callback_140E61060* pData = (Callback_140E61060*)(g_0000000141CF8050 ? g_0000000141CF8050(pRegistry->pData, nBytes, 8, 0) : sub_0000000140771CE0(pRegistry->pData, nBytes, 8, 0));
            if (!pData)
                return true;
            pRegistry->pData = pData;
            pRegistry->nCapacity = nNew;
        }
        pRegistry->nCount = nCount + 1;
        Callback_140E61060* pEntry = &pRegistry->pData[nCount];
        if (pEntry)
        {
            pEntry->pObject = pObject;
            pEntry->pfnHandler = sub_0000000140E61180;
        }
        return true;
    }();
}
