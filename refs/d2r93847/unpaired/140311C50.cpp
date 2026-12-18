// Runs 0x140323CE0 on the object at +0x08 with the value behind the argument; returns that object's first pointer.

struct sub_0000000140311C50_Inner
{
    void* pValue;                                    // +0x00
};

struct sub_0000000140311C50_Owner
{
    void* pUnknown;                                  // +0x00
    sub_0000000140311C50_Inner* pInner;                     // +0x08
};

void sub_0000000140323CE0(sub_0000000140311C50_Inner* pInner, void* pValue);   // 0x0000000140323CE0

// 0x0000000140311C50
void* sub_0000000140311C50(sub_0000000140311C50_Owner* pOwner, void** ppValue)
{
    sub_0000000140323CE0(pOwner->pInner, *ppValue);
    return pOwner->pInner->pValue;
}
