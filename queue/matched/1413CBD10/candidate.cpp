// True when the byte the second argument points to equals the byte at +0x08.

struct sub_00000001413CBD10_Object
{
    char unk0x00[0x8];
    unsigned char nValue;           // +0x08
};

// 0x00000001413CBD10
bool sub_00000001413CBD10(const sub_00000001413CBD10_Object* pObject, const unsigned char* pValue)
{
    return *pValue == pObject->nValue;
}
