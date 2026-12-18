// True when the size the stream at +0x10 reports (ninth virtual function) has reached the limit at +0x20.

struct sub_00000001410EBFE0_Stream
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    virtual void Virtual5();
    virtual void Virtual6();
    virtual void Virtual7();
    virtual unsigned long long Virtual8();
};

struct sub_00000001410EBFE0_Object
{
    char _unk0x00[0x10];
    sub_00000001410EBFE0_Stream* pStream;            // +0x10
    char _unk0x18[0x8];
    unsigned long long nLimit;                       // +0x20
};

// 0x00000001410EBFE0
bool sub_00000001410EBFE0(void* pUnused, sub_00000001410EBFE0_Object* pObject)
{
    return pObject->pStream->Virtual8() >= pObject->nLimit;
}
