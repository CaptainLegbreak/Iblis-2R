// Runs 0x1403A6940 on the object at +0x08 with the value behind the argument; returns that object's first pointer.

struct sub_0000000140394370_Inner
{
    void* pValue;                                    // +0x00
};

struct sub_0000000140394370_Owner
{
    void* pUnknown;                                  // +0x00
    sub_0000000140394370_Inner* pInner;                     // +0x08
};

void sub_00000001403A6940(sub_0000000140394370_Inner* pInner, void* pValue);   // 0x00000001403A6940

// 0x0000000140394370
void* sub_0000000140394370(sub_0000000140394370_Owner* pOwner, void** ppValue)
{
    sub_00000001403A6940(pOwner->pInner, *ppValue);
    return pOwner->pInner->pValue;
}
