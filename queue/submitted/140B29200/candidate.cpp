// Copies the pointer at +0x40 to the output and reports success.

struct sub_0000000140B29200_Object
{
    char unk0x00[0x40];
    void* pValue;                   // +0x40
};

// 0x0000000140B29200
bool sub_0000000140B29200(sub_0000000140B29200_Object* pObject, void** ppValue)
{
    *ppValue = pObject->pValue;
    return true;
}
