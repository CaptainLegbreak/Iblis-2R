// Runs 0x140334830 on the object at +0x08 with the value behind the argument; returns that object's first pointer.

struct sub_000000014032AC90_Inner
{
    void* pValue;                                    // +0x00
};

struct sub_000000014032AC90_Owner
{
    void* pUnknown;                                  // +0x00
    sub_000000014032AC90_Inner* pInner;                     // +0x08
};

void sub_0000000140334830(sub_000000014032AC90_Inner* pInner, void* pValue);   // 0x0000000140334830

// 0x000000014032AC90
void* sub_000000014032AC90(sub_000000014032AC90_Owner* pOwner, void** ppValue)
{
    sub_0000000140334830(pOwner->pInner, *ppValue);
    return pOwner->pInner->pValue;
}
