// Copies the pointer at +0x08 to where the output reference points.

struct sub_0000000140909D70_Object
{
    char unk0x00[0x8];
    void* pValue;                   // +0x08
};

// 0x0000000140909D70
void sub_0000000140909D70(const sub_0000000140909D70_Object* pObject, void** const& rpOut)
{
    *rpOut = pObject->pValue;
}
