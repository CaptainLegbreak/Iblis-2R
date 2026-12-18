// The object's value (its virtual at +0x40) plus its encoded size: 1 below 0x80, else 0x141B0B540's. Written from
// the disassembly.

struct sub_0000000141B15EC0_Object
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03();
    virtual void Virtual04(); virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07();
    virtual unsigned int Virtual08();
};

int sub_0000000141B0B540(unsigned int nValue);   // 0x0000000141B0B540

// 0x0000000141B15EC0
int sub_0000000141B15EC0(sub_0000000141B15EC0_Object* pObject)
{
    const unsigned int nValue = pObject->Virtual08();
    return (nValue < 0x80 ? 1 : sub_0000000141B0B540(nValue)) + nValue;
}
