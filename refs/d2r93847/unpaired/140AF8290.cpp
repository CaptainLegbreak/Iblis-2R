// Passes the object's fifth virtual function result to 0x140A73710 with the global at 0x1434CE690; returns false.

struct sub_0000000140AF8290_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void* Virtual4();
};

void sub_0000000140A73710(void* pOwner, void* pValue);   // 0x0000000140A73710
extern void* g_00000001434CE690;   // 0x00000001434CE690

// 0x0000000140AF8290
bool sub_0000000140AF8290(void* pUnused, sub_0000000140AF8290_Object* pObject)
{
    sub_0000000140A73710(g_00000001434CE690, pObject->Virtual4());
    return false;
}
