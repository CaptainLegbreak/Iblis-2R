// Runs 0x141BBE6B0 on the pointer kept at +0x38 with the second argument, and returns the second argument.

struct sub_0000000141BE8720_Object
{
    char _unk0x00[0x38];
    void* pTarget;                                   // +0x38
};

void sub_0000000141BBE6B0(void* pTarget, void* pValue);   // 0x0000000141BBE6B0

// 0x0000000141BE8720
void* sub_0000000141BE8720(sub_0000000141BE8720_Object* pObject, void* pValue)
{
    sub_0000000141BBE6B0(pObject->pTarget, pValue);
    return pValue;
}
