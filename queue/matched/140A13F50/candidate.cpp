// Sets the 32-bit value at +0x78 to 0x28 and returns 0.

struct sub_0000000140A13F50_Object
{
    char unk0x00[0x78];
    int nValue;                     // +0x78
};

// 0x0000000140A13F50
int sub_0000000140A13F50(sub_0000000140A13F50_Object* pObject)
{
    pObject->nValue = 0x28;
    return 0;
}
