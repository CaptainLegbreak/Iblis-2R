struct sub_0000000140B73E60_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    virtual void Virtual5();
    virtual void Virtual6();
};

void sub_0000000140B73E90(void* pObject);   // 0x0000000140B73E90

// 0x0000000140B73E60
void sub_0000000140B73E60(sub_0000000140B73E60_Object* pObject)
{
    sub_0000000140B73E90((char*)pObject + 0x378);
    pObject->Virtual6();
}
