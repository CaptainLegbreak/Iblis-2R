// 0x0000000140B44A90  releases an owned object and closes a handle

struct sub_0000000140B44A90_Ref
{
    void* pObject;  // 0x00
};

struct sub_0000000140B44A90_Owner
{
    void* hHandle;                      // 0x00
    void* pUnused08;                    // 0x08
    sub_0000000140B44A90_Ref tRef;      // 0x10
};

struct D2Object140B44940Strc;
void sub_0000000140B44940(D2Object140B44940Strc** ppObject);   // 0x0000000140B44940
void sub_0000000141517032(void* hHandle);   // 0x0000000141517032

// 0x0000000140B44A90
void sub_0000000140B44A90(sub_0000000140B44A90_Owner* pOwner)
{
    if (pOwner->tRef.pObject)
        sub_0000000140B44940((D2Object140B44940Strc**)&pOwner->tRef);
    if (pOwner->hHandle)
    {
        sub_0000000141517032(pOwner->hHandle);
        pOwner->hHandle = nullptr;
    }
}
