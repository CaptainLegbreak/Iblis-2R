// Clears the 32-bit value at +0x1B4, then calls sub_00000001406060E0 on the object.

struct sub_0000000140498420_Object
{
    char unk0x000[0x1B4];
    int nValue;                     // +0x1B4
};

void sub_00000001406060E0(sub_0000000140498420_Object* pObject);   // 0x00000001406060E0
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

// 0x0000000140498420
void sub_0000000140498420(sub_0000000140498420_Object* pObject)
{
    pObject->nValue = 0;
    return sub_00000001406060E0(pObject);
}
