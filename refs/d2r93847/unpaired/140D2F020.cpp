// iblis: std:c++17
struct sub_0000000140D2F020_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
};

void sub_0000000140D2EC90(sub_0000000140D2F020_Object* pObject);   // 0x0000000140D2EC90
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)
void sub_0000000140D2E330(sub_0000000140D2F020_Object* pObject);   // 0x0000000140D2E330
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)

// 0x0000000140D2F020
void sub_0000000140D2F020(sub_0000000140D2F020_Object* pObject)
{
    sub_0000000140D2EC90(pObject);
    pObject->Virtual2();
    sub_0000000140D2E330(pObject);
}
