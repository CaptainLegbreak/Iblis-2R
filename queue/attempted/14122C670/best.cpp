// 0x000000014122C670  refreshes a cached count from a handle's implementation

struct sub_000000014122C670_Impl
{
    void* pUnused00;    // 0x00
    void* pData;        // 0x08
};

struct sub_000000014122C670_Handle
{
    sub_000000014122C670_Impl* pImpl;   // 0x00
    int nUnused08;                      // 0x08
    int nCount;                         // 0x0C
};

struct sub_000000014122C670_Owner
{
    void* pUnused00;                        // 0x00
    sub_000000014122C670_Handle tHandle;    // 0x08
};

int sub_0000000140A6CFB0(sub_000000014122C670_Handle* pHandle, int nArg);   // 0x0000000140A6CFB0

// 0x000000014122C670
int sub_000000014122C670(sub_000000014122C670_Owner* pOwner)
{
    int nCount = 0;
    if (pOwner->tHandle.pImpl && pOwner->tHandle.pImpl->pData)
        nCount = sub_0000000140A6CFB0(&pOwner->tHandle, 0);
    pOwner->tHandle.nCount = nCount;
    return nCount;
}
