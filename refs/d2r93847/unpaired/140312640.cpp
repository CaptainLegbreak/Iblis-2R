// Runs 0x140324270 on the object at +0x08 with the value behind the argument; returns that object's first pointer.

struct sub_0000000140312640_Inner
{
    void* pValue;                                    // +0x00
};

struct sub_0000000140312640_Owner
{
    void* pUnknown;                                  // +0x00
    sub_0000000140312640_Inner* pInner;                     // +0x08
};

void sub_0000000140324270(sub_0000000140312640_Inner* pInner, void* pValue);   // 0x0000000140324270

// 0x0000000140312640
void* sub_0000000140312640(sub_0000000140312640_Owner* pOwner, void** ppValue)
{
    sub_0000000140324270(pOwner->pInner, *ppValue);
    return pOwner->pInner->pValue;
}
