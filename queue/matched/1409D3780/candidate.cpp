// 0x00000001409D3780  for each of three slots, asks the device four times for a value (from the global state's
// block at +0x1E0) and hands each result to that slot's entry

char* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs returns the global state block, whose +0x1E0 field is passed on; the starter stubs declare it void
void sub_00000001402CA6E0(void* pEntry, void** ppValue);   // 0x00000001402CA6E0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Device_1409D3780;

struct DeviceVtbl_1409D3780
{
    void* aSlots[29];
    void (*Create)(Device_1409D3780* pDevice, void** ppHandle, void* pDesc, void** ppValue);   // +0xE8
};

struct Device_1409D3780
{
    DeviceVtbl_1409D3780* lpVtbl;
};

struct Context_1409D3780
{
    char aPad0[0x10];
    Device_1409D3780* pDevice;      // 0x10
};

struct Entry_1409D3780
{
    char aData[0x38];
};

struct Owner_1409D3780
{
    char aPad0[0x208];
    Entry_1409D3780 aEntries[3];    // 0x208
};

// 0x00000001409D3780
void sub_00000001409D3780(Owner_1409D3780* pOwner, Context_1409D3780* pContext)
{
    for (unsigned int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            void* pValue;
            void* pHandle;
            Device_1409D3780* pDevice = pContext->pDevice;
            void (*pfnCreate)(Device_1409D3780*, void**, void*, void**) = pDevice->lpVtbl->Create;
            pfnCreate(pDevice, &pHandle, sub_000000014085BA30() + 0x1E0, &pValue);
            sub_00000001402CA6E0(&pOwner->aEntries[(int)i], &pValue);
        }
    }
}
