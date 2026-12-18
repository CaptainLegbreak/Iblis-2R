// The int at +0x08 of the value 0x140A730D0 returns for the object the fifth virtual function gives.

struct sub_0000000140A73E20_Value
{
    void* pUnknown;                                  // +0x00
    int nValue;                                      // +0x08
};

struct sub_0000000140A73E20_Inner
{
    sub_0000000140A73E20_Value Get();   // 0x0000000140A730D0
};

struct sub_0000000140A73E20_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual sub_0000000140A73E20_Inner* Virtual4();

    int GetValue();
};

// 0x0000000140A73E20
int sub_0000000140A73E20_Object::GetValue()
{
    return Virtual4()->Get().nValue;
}
