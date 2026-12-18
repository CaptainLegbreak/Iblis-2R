// Runs 0x1418F6ED0 on the object, then its fourth virtual function; returns the object.

struct sub_0000000141808D10_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();

    sub_0000000141808D10_Object* Reset();
};

void sub_00000001418F6ED0(sub_0000000141808D10_Object* pObject);   // 0x00000001418F6ED0

// 0x0000000141808D10
sub_0000000141808D10_Object* sub_0000000141808D10_Object::Reset()
{
    sub_00000001418F6ED0(this);
    Virtual3();
    return this;
}
