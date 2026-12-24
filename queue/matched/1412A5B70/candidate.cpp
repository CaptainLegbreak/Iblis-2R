// True when the 32-bit value at +0x14 is 1.

struct sub_00000001412A5B70_Object
{
    char unk0x00[0x14];
    int nValue;                     // +0x14
};

// 0x00000001412A5B70
int sub_00000001412A5B70(sub_00000001412A5B70_Object* pObject)
{
    return pObject->nValue == 1;
}
