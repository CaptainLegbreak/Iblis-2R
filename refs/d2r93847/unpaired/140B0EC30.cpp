// D2R-only: runs the object's virtual at slot 26 (+0xD0) when the check passes. Written from the disassembly.

struct Unk_140B0EC30
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25();
    virtual bool V26();   // +0xD0
};

unsigned char sub_0000000140AB5FD0(void* pObject);   // 0x0000000140AB5FD0

// 0x0000000140B0EC30
bool sub_0000000140B0EC30(Unk_140B0EC30* pThis)
{
    if (!sub_0000000140AB5FD0(pThis))
    {
        return false;
    }
    return pThis->V26();
}
