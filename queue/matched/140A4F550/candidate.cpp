// When the referenced count is not positive, copies the pointers at +0x118 and +0x120 to the two outputs.

struct sub_0000000140A4F550_Object
{
    char unk0x000[0x118];
    void* pFirst;                   // +0x118
    void* pSecond;                  // +0x120
};

// 0x0000000140A4F550
void sub_0000000140A4F550(const sub_0000000140A4F550_Object* pObject, void** ppFirst, void** ppSecond, const int* pnCount)
{
    if (*pnCount <= 0)
    {
        *ppFirst = pObject->pFirst;
        *ppSecond = pObject->pSecond;
    }
}
