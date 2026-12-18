// 0 when the object's virtual at +0xB0 accepts and the value at +0x174 is 0, else 1. Written from the disassembly.

struct sub_0000000140B27EE0_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03();
    virtual void Virtual04(); virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07();
    virtual void Virtual08(); virtual void Virtual09(); virtual void Virtual10(); virtual void Virtual11();
    virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14(); virtual void Virtual15();
    virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18(); virtual void Virtual19();
    virtual void Virtual20(); virtual void Virtual21();
    virtual bool Virtual22();
    char _unk0x008[0x16C];
    int n174;                                        // +0x174
};

// 0x0000000140B27EE0
int sub_0000000140B27EE0(sub_0000000140B27EE0_Object* pObject)
{
    const int nValue = pObject->n174;
    if (pObject->Virtual22() && !nValue)
        return 0;
    return 1;
}
