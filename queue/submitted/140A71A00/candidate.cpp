// A pointer into a buffer: the base passed in plus the 32-bit offset the object keeps at +0x30.

struct sub_0000000140A71A00_Object
{
    char unk0x00[0x30];
    int nOffset;                    // +0x30
};

// 0x0000000140A71A00
char* sub_0000000140A71A00(sub_0000000140A71A00_Object* pObject, char* pBase)
{
    return pBase + pObject->nOffset;
}
