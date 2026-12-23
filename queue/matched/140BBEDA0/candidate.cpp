// 0x0000000140BBEDA0  releases an owned object and closes a handle

struct sub_0000000140BBEDA0_Ref
{
    void* pObject;  // 0x00
};

struct sub_0000000140BBEDA0_Owner
{
    void* hHandle;                      // 0x00
    void* pUnused08;                    // 0x08
    sub_0000000140BBEDA0_Ref tRef;      // 0x10
};

struct D2Object140BBEC50Strc;
void sub_0000000140BBEC50(D2Object140BBEC50Strc** ppObject);   // 0x0000000140BBEC50
void sub_00000001415A56F2(void* hHandle);   // 0x00000001415A56F2

// 0x0000000140BBEDA0
void sub_0000000140BBEDA0(sub_0000000140BBEDA0_Owner* pOwner)
{
    if (pOwner->tRef.pObject)
        sub_0000000140BBEC50((D2Object140BBEC50Strc**)&pOwner->tRef);
    if (pOwner->hHandle)
    {
        sub_00000001415A56F2(pOwner->hHandle);
        pOwner->hHandle = nullptr;
    }
}
