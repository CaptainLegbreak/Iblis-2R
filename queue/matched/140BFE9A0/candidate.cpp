// Resets the object through 0x140BFFE60 with two zeros, then sets its state (+8) to 2.

struct sub_0000000140BFE9A0_Object
{
    void* pUnk0x00;                                  // +0x00
    int nState;                                      // +0x08
};

void sub_0000000140BFFE60(sub_0000000140BFE9A0_Object* pObject, void* pFirst, void* pSecond);   // 0x0000000140BFFE60

// 0x0000000140BFE9A0
void sub_0000000140BFE9A0(sub_0000000140BFE9A0_Object* pObject)
{
    sub_0000000140BFFE60(pObject, nullptr, nullptr);
    pObject->nState = 2;
}
