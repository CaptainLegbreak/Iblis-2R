// Returns -1 when the pointer at +0x78 is set, 0 otherwise.

struct sub_0000000140B7E9F0_Object
{
    char unk0x00[0x78];
    void* pValue;                   // +0x78
};

// 0x0000000140B7E9F0
long long sub_0000000140B7E9F0(const sub_0000000140B7E9F0_Object* pObject)
{
    return pObject->pValue ? -1 : 0;
}
