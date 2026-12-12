// Copies the pointer at +0x08 to where the output reference points.

struct sub_000000014097C790_Object
{
    char unk0x00[0x8];
    void* pValue;                   // +0x08
};

// 0x000000014097C790
void sub_000000014097C790(const sub_000000014097C790_Object* pObject, void** const& rpOut)
{
    *rpOut = pObject->pValue;
}
