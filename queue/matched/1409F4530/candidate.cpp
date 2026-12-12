// Clears the two 8-byte values at +0x20 and +0x18, in that order.

struct sub_00000001409F4530_Object
{
    char unk0x00[0x18];
    unsigned long long nFirst;      // +0x18
    void* pSecond;                  // +0x20
};

// 0x00000001409F4530
void sub_00000001409F4530(sub_00000001409F4530_Object* pObject)
{
    pObject->pSecond = nullptr;
    pObject->nFirst = 0;
}
