// Hands the object to the third virtual function of the owner its eleventh virtual function returns.

struct sub_0000000141150F50_Object;

struct sub_0000000141150F50_Owner
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2(sub_0000000141150F50_Object* pObject);
};

struct sub_0000000141150F50_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    virtual void Virtual5();
    virtual void Virtual6();
    virtual void Virtual7();
    virtual void Virtual8();
    virtual void Virtual9();
    virtual sub_0000000141150F50_Owner* Virtual10();

    void Release();
};

// 0x0000000141150F50
void sub_0000000141150F50_Object::Release()
{
    sub_0000000141150F50_Owner* pOwner = Virtual10();
    pOwner->Virtual2(this);
}
