extern char g_0000000141C1C7A8[];   // 0x0000000141C1C7A8
struct Owner_14088FB00
{
    void Add(void* pItem);   // 0x000000014088FB00
};

struct HandleOps_140C93D10
{
    void* pfn00;
    void* pfn08;
    void* pfn10;
    void (*pfnDestroy)(void* pTarget);  // 0x18
};

struct Handle_140C93D10
{
    void* p00;                          // 0x00
    HandleOps_140C93D10* pOps;          // 0x08
    int nState;                         // 0x10
    char pad14[0x30 - 0x14];
    void* pTarget;                      // 0x30

    void Reset()
    {
        int nResult;
        if (pOps && pTarget)
        {
            pOps->pfnDestroy(pTarget);
            pOps = 0;
            p00 = 0;
            pTarget = 0;
            nResult = 0;
        }
        else
        {
            nResult = 1;
        }
        nState = nResult;
    }
};

inline void Reset_140C93D10(Handle_140C93D10* pHandle)
{
    if (pHandle)
        pHandle->Reset();
}

struct Owner_140C93D10
{
    char pad00[8];
    Handle_140C93D10 tHandle;           // 0x08
    Handle_140C93D10 tOptional;         // 0x40
    bool bHasOptional;                  // 0x78
    char pad79[7];
    void** ppPooled;                    // 0x80
};

// 0x0000000140C93D10
void sub_0000000140C93D10(Owner_140C93D10* pThis)
{
    if (*pThis->ppPooled)
    {
        ((Owner_14088FB00*)g_0000000141C1C7A8)->Add(*pThis->ppPooled);
        *pThis->ppPooled = 0;
    }
    pThis->ppPooled = 0;
    Reset_140C93D10(&pThis->tHandle);
    if (pThis->bHasOptional)
        Reset_140C93D10(&pThis->tOptional);
    pThis->bHasOptional = false;
}

