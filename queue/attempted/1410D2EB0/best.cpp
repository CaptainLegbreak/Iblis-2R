struct D2Object1410D2EB0Strc
{
    char pad0x00[0x18];
    float f18;                          // 0x18
};

// iblis: differs this caller stores the xmm0 result to a float field right after the call, so it returns float
float sub_00000001407E3050();   // 0x00000001407E3050

// 0x00000001410D2EB0
D2Object1410D2EB0Strc* sub_00000001410D2EB0(D2Object1410D2EB0Strc* pObject)
{
    pObject->f18 = sub_00000001407E3050();
    return pObject;
}
