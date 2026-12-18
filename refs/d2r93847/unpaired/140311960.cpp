// Runs 0x140324110 on the object at +0x08 with the value behind the argument; returns that object's first pointer.

struct sub_0000000140311960_Inner
{
    void* pValue;                                    // +0x00
};

struct sub_0000000140311960_Owner
{
    void* pUnknown;                                  // +0x00
    sub_0000000140311960_Inner* pInner;                     // +0x08
};

void sub_0000000140324110(sub_0000000140311960_Inner* pInner, void* pValue);   // 0x0000000140324110

// 0x0000000140311960
void* sub_0000000140311960(sub_0000000140311960_Owner* pOwner, void** ppValue)
{
    sub_0000000140324110(pOwner->pInner, *ppValue);
    return pOwner->pInner->pValue;
}
