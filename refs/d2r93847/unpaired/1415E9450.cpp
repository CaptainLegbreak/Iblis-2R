// Runs 0x1415E2C40 and hands the argument to the sink at +0x88 (its virtual at +0x08); returns 0. Written from the
// disassembly.

struct sub_00000001415E9450_Sink
{
    virtual void Virtual00();
    virtual void Write(void* pArg);
};

struct sub_00000001415E9450_Object
{
    char _unk0x00[0x88];
    sub_00000001415E9450_Sink* pSink;                // +0x88
};

int sub_00000001415E2C40(void* pContext, void* pObject);   // 0x00000001415E2C40

// 0x00000001415E9450
int sub_00000001415E9450(sub_00000001415E9450_Object* pObject, void* pArg)
{
    sub_00000001415E2C40(pObject, pArg);
    pObject->pSink->Write(pArg);
    return 0;
}
