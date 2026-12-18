// BGSAccountStorage.cpp: forwards a copy of the first value and the second pointer to 0x1413C6930 for the object
// at +0x08.

struct sub_00000001413C7A70_Owner
{
    void* pUnknown;                                  // +0x00
    void* pTarget;                                   // +0x08
};

void sub_00000001413C6930(void* pTarget, void** ppValue, void* pArg);   // 0x00000001413C6930

// 0x00000001413C7A70
void sub_00000001413C7A70(sub_00000001413C7A70_Owner* pOwner, void* const* ppValue, void** ppArg)
{
    void* pValue = *ppValue;
    sub_00000001413C6930(pOwner->pTarget, &pValue, *ppArg);
}
