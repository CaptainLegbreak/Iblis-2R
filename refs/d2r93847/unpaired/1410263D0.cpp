struct sub_00000001410263D0_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4(int nValue);

    void Run();
};

void sub_00000001410079E0(sub_00000001410263D0_Object* pObject);   // 0x00000001410079E0

// 0x00000001410263D0
void sub_00000001410263D0_Object::Run()
{
    Virtual4(0);
    sub_00000001410079E0(this);
}
