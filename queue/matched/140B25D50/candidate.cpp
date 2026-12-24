// Returns 0x17 when the pointer at +0x08 of the second argument is null, 0 otherwise.

struct sub_0000000140B25D50_Object
{
    char unk0x00[0x8];
    void* pValue;                   // +0x08
};

// 0x0000000140B25D50
int sub_0000000140B25D50(void* pUnused, const sub_0000000140B25D50_Object* pObject)
{
    return pObject->pValue ? 0 : 0x17;
}
