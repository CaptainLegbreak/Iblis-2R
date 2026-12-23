extern char g_0000000141D0B978[];   // 0x0000000141D0B978
struct Owner_1409010A0
{
    void Add(void* pItem);   // 0x00000001409010A0
};

struct HandleOps_140D16770
{
    void* pfn00;
    void* pfn08;
    void* pfn10;
    void (*pfnDestroy)(void* pTarget);  // 0x18
};

struct Handle_140D16770
{
    void* p00;                          // 0x00
    HandleOps_140D16770* pOps;          // 0x08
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

inline void Reset_140D16770(Handle_140D16770* pHandle)
{
    if (pHandle)
        pHandle->Reset();
}

struct Owner_140D16770
{
    char pad00[8];
    Handle_140D16770 tHandle;           // 0x08
    Handle_140D16770 tOptional;         // 0x40
    bool bHasOptional;                  // 0x78
    char pad79[7];
    void** ppPooled;                    // 0x80
};

// 0x0000000140D16770
void sub_0000000140D16770(Owner_140D16770* pThis)
{
    if (*pThis->ppPooled)
    {
        ((Owner_1409010A0*)g_0000000141D0B978)->Add(*pThis->ppPooled);
        *pThis->ppPooled = 0;
    }
    pThis->ppPooled = 0;
    Reset_140D16770(&pThis->tHandle);
    if (pThis->bHasOptional)
        Reset_140D16770(&pThis->tOptional);
    pThis->bHasOptional = false;
}

