struct D2Owner140B16F60Strc
{
    char pad0x00[0x7C0];
    void* pResource;                    // 0x7C0
};

struct D2Object140B16F60Strc
{
    char pad0x00[0x18];
    D2Owner140B16F60Strc* pOwner;       // 0x18
};

typedef void (*FreeFunc)(void* pResource);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

// 0x0000000140B16F60
void sub_0000000140B16F60(D2Object140B16F60Strc* pObject)
{
    D2Owner140B16F60Strc* pOwner = pObject->pOwner;
    if (pOwner->pResource)
    {
        gpfn_00000001418A86E8(pOwner->pResource);
        pOwner->pResource = nullptr;
    }
}
