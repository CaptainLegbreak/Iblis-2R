// Runs 0x140323E60 on the object at +0x08 with the value behind the argument; returns that object's first pointer.

struct sub_00000001403120C0_Inner
{
    void* pValue;                                    // +0x00
};

struct sub_00000001403120C0_Owner
{
    void* pUnknown;                                  // +0x00
    sub_00000001403120C0_Inner* pInner;                     // +0x08
};

void sub_0000000140323E60(sub_00000001403120C0_Inner* pInner, void* pValue);   // 0x0000000140323E60

// 0x00000001403120C0
void* sub_00000001403120C0(sub_00000001403120C0_Owner* pOwner, void** ppValue)
{
    sub_0000000140323E60(pOwner->pInner, *ppValue);
    return pOwner->pInner->pValue;
}
