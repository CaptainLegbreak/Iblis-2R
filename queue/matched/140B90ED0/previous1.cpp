struct D2Owner140B90ED0Strc
{
    char pad0x00[0x7C0];
    void* pResource;                    // 0x7C0
};

struct D2Object140B90ED0Strc
{
    char pad0x00[0x18];
    D2Owner140B90ED0Strc* pOwner;       // 0x18
};

typedef void (*D2FnRelease140B90ED0)(void* pResource);
extern D2FnRelease140B90ED0 gpfn_0000000141997548;   // 0x0000000141997548

// 0x0000000140B90ED0
void sub_0000000140B90ED0(D2Object140B90ED0Strc* pObject)
{
    D2Owner140B90ED0Strc* pOwner = pObject->pOwner;
    if (pOwner->pResource)
    {
        gpfn_0000000141997548(pOwner->pResource);
        pOwner->pResource = nullptr;
    }
}
