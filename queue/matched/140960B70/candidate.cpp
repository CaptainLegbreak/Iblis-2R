// 0x0000000140960B70  for each of three slots, asks the device four times for a value (from the global state's
// block at +0x1E0) and hands each result to that slot's entry

char* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs returns the global state block, whose +0x1E0 field is passed on; the starter stubs declare it void
void sub_00000001402811F0(void* pEntry, void** ppValue);   // 0x00000001402811F0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Device_140960B70;

struct DeviceVtbl_140960B70
{
    void* aSlots[29];
    void (*Create)(Device_140960B70* pDevice, void** ppHandle, void* pDesc, void** ppValue);   // +0xE8
};

struct Device_140960B70
{
    DeviceVtbl_140960B70* lpVtbl;
};

struct Context_140960B70
{
    char aPad0[0x10];
    Device_140960B70* pDevice;      // 0x10
};

struct Entry_140960B70
{
    char aData[0x38];
};

struct Owner_140960B70
{
    char aPad0[0x208];
    Entry_140960B70 aEntries[3];    // 0x208
};

// 0x0000000140960B70
void sub_0000000140960B70(Owner_140960B70* pOwner, Context_140960B70* pContext)
{
    for (unsigned int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            void* pValue;
            void* pHandle;
            Device_140960B70* pDevice = pContext->pDevice;
            void (*pfnCreate)(Device_140960B70*, void**, void*, void**) = pDevice->lpVtbl->Create;
            pfnCreate(pDevice, &pHandle, sub_00000001407EA880() + 0x1C8, &pValue);
            sub_00000001402811F0(&pOwner->aEntries[(int)i], &pValue);
        }
    }
}
