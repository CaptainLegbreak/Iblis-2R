// Runs the object's eighth virtual function, then its sixth.

struct sub_0000000140A010E0_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    virtual void Virtual5();
    virtual void Virtual6();
    virtual void Virtual7();

    void Run();
};

// 0x0000000140A010E0
void sub_0000000140A010E0_Object::Run()
{
    Virtual7();
    Virtual5();
}
