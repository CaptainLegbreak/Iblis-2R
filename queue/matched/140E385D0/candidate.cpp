struct Target_140E385D0
{
    char pad0[0x47B4];
    unsigned int nSize;     // 0x47B4
};

struct Inner_140E385D0
{
    char pad0[0x18];
    Target_140E385D0** ppTarget;    // 0x18
};

struct Device_140E385D0
{
    char pad0[0x1B0];
    unsigned int nSize;     // 0x1B0
    char pad1B4[0x1C0 - 0x1B4];
    Inner_140E385D0* pInner;    // 0x1C0
};

// 0x0000000140E385D0
int sub_0000000140E385D0(Device_140E385D0* pDevice, const unsigned int* pSize)
{
    unsigned int nSize = *pSize;
    if (nSize && (nSize - 32 > 0x3E0 || (nSize & (nSize - 1))))
        return 8;
    pDevice->nSize = nSize;
    if (pDevice->pInner)
        (*pDevice->pInner->ppTarget)->nSize = nSize;
    return 0;
}
