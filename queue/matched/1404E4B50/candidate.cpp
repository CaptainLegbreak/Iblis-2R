// Clears the 32-bit value at +0x1B4, then calls sub_0000000140675990 on the object.

struct sub_00000001404E4B50_Object
{
    char unk0x000[0x1B4];
    int nValue;                     // +0x1B4
};

void sub_0000000140675990(sub_00000001404E4B50_Object* pObject);   // 0x0000000140675990
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

// 0x00000001404E4B50
void sub_00000001404E4B50(sub_00000001404E4B50_Object* pObject)
{
    pObject->nValue = 0;
    return sub_0000000140675990(pObject);
}
