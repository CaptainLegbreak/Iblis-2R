// Clears the two 8-byte values at +0x20 and +0x18, in that order.

struct sub_0000000140981920_Object
{
    char unk0x00[0x18];
    unsigned long long nFirst;      // +0x18
    void* pSecond;                  // +0x20
};

// 0x0000000140981920
void sub_0000000140981920(sub_0000000140981920_Object* pObject)
{
    pObject->pSecond = nullptr;
    pObject->nFirst = 0;
}
