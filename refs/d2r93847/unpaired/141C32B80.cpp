// Runs 0x141C31B30 on the pointer kept at +0x8 with the second argument, and returns the second argument.

struct sub_0000000141C32B80_Object
{
    char _unk0x00[0x8];
    void* pTarget;                                   // +0x8
};

void sub_0000000141C31B30(void* pTarget, void* pValue);   // 0x0000000141C31B30

// 0x0000000141C32B80
void* sub_0000000141C32B80(sub_0000000141C32B80_Object* pObject, void* pValue)
{
    sub_0000000141C31B30(pObject->pTarget, pValue);
    return pValue;
}
