// Calls the object's second virtual when the state at +0x38 is 1, then clears the state. Written from the
// disassembly.

struct sub_0000000140A3DBE0_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    char _unk0x08[0x30];
    int nState;                                      // +0x38
};

// 0x0000000140A3DBE0
void sub_0000000140A3DBE0(sub_0000000140A3DBE0_Object* pObject)
{
    if (pObject->nState == 1)
    {
        pObject->Virtual1();
    }

    pObject->nState = 0;
}
