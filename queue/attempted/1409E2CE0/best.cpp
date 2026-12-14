struct Memory_1409E2CE0
{
    void* p00;
    void* p08;
    void (*pfnFree)(Memory_1409E2CE0* pMemory, void* pBlock);   // 0x10
};

struct Funcs_1409E2CE0
{
    void* p00;
    void* p08;
    void (*pfnDone)(void* pItem);                                // 0x10
};

struct Info_1409E2CE0
{
    char _unk0x000[0x8B0];
    unsigned int nCount;                                         // 0x8B0
};

struct Library_1409E2CE0
{
    char _unk0x000[0x98];
    Memory_1409E2CE0* pMemory;                                   // 0x98
    char _unk0x0A0[0x3A8 - 0xA0];
    Info_1409E2CE0* pInfo;                                       // 0x3A8
};

struct Owner_1409E2CE0
{
    Library_1409E2CE0* pLibrary;                                 // 0x00
    char _unk0x08[0x30];
    void*** ppItems;                                             // 0x38
};

Funcs_1409E2CE0* sub_00000001409E2C30(Owner_1409E2CE0* pOwner);   // 0x00000001409E2C30

// 0x00000001409E2CE0
void sub_00000001409E2CE0(Owner_1409E2CE0* pOwner)
{
    Memory_1409E2CE0* pMemory = pOwner->pLibrary->pMemory;
    Info_1409E2CE0* pInfo = pOwner->pLibrary->pInfo;
    void** pItems = *pOwner->ppItems;
    if (!pItems)
        return;
    Funcs_1409E2CE0* pFuncs = sub_00000001409E2C30(pOwner);
    if (pFuncs)
    {
        pFuncs->pfnDone(pItems[0]);
        for (unsigned int i = pInfo->nCount; i != 0; )
        {
            --i;
            pFuncs->pfnDone(pItems[i + 1]);
        }
    }
    pMemory->pfnFree(pMemory, pItems);
}
