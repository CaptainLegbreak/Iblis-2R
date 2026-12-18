// Returns the float at +0xB0 of the object it is given.

struct sub_0000000140A175C0_Object
{
    char _unk0x00[0xB0];
    float fFieldB0;                                  // +0xB0
};

// 0x0000000140A175C0
float sub_0000000140A175C0(const sub_0000000140A175C0_Object* pObject)
{
    return pObject->fFieldB0;
}
