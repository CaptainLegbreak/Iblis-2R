// Resets the object through 0x140C7B740 with two zeros, then sets its state (+8) to 2.

struct sub_0000000140C79FE0_Object
{
    void* pUnk0x00;                                  // +0x00
    int nState;                                      // +0x08
};

void sub_0000000140C7B740(sub_0000000140C79FE0_Object* pObject, void* pFirst, void* pSecond);   // 0x0000000140C7B740

// 0x0000000140C79FE0
void sub_0000000140C79FE0(sub_0000000140C79FE0_Object* pObject)
{
    sub_0000000140C7B740(pObject, nullptr, nullptr);
    pObject->nState = 2;
}
