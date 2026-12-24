// Clears the two 8-byte values at +0x08 and +0x10.

struct sub_0000000140796B60_Object
{
    char unk0x00[0x8];
    void* pFirst;                   // +0x08
    unsigned long long nSecond;     // +0x10
};

// 0x0000000140796B60
void sub_0000000140796B60(sub_0000000140796B60_Object* pObject)
{
    pObject->pFirst = nullptr;
    pObject->nSecond = 0;
}
