// 0x00000001413BC180  constructor: owner (+0x00), a set flag (+0x08) and an optional value (+0x10, flag +0x38)
// D2R-only. The optional is copied from the source's optional (flag +0x28) through 0x140886A70 when it holds a value.

struct sub_00000001413BC180_Optional
{
    unsigned char aStorage[0x28];                      // +0x00
    bool bHasValue;                                    // +0x28
};

struct sub_00000001413BC180_Value
{
    void sub_0000000140886A70(const sub_00000001413BC180_Optional& tSource);   // 0x0000000140886A70
};

struct sub_00000001413BC180_Object
{
    void* pOwner;                                      // +0x00
    bool bSet;                                         // +0x08
    char _unk0x09[0x07];
    sub_00000001413BC180_Value tValue;                 // +0x10
    char _unk0x11[0x38 - 0x11];
    bool bHasValue;                                    // +0x38

    sub_00000001413BC180_Object(void* pNewOwner, const sub_00000001413BC180_Optional& tSource);
};

// 0x00000001413BC180
sub_00000001413BC180_Object::sub_00000001413BC180_Object(void* pNewOwner, const sub_00000001413BC180_Optional& tSource)
{
    bSet = true;
    pOwner = pNewOwner;
    bHasValue = false;
    if (tSource.bHasValue)
    {
        tValue.sub_0000000140886A70(tSource);
    }
}
