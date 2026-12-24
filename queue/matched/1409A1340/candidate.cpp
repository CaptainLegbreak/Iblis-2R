// Sets the 32-bit value at +0x78 to 0x28 and returns 0.

struct sub_00000001409A1340_Object
{
    char unk0x00[0x78];
    int nValue;                     // +0x78
};

// 0x00000001409A1340
int sub_00000001409A1340(sub_00000001409A1340_Object* pObject)
{
    pObject->nValue = 0x28;
    return 0;
}
