struct D2Visitor141480940Strc
{
    virtual void Virtual00();
    virtual void Visit(void* p40, void* p8);
};

struct D2Object141480940Strc
{
    void* p0;                           // 0x00
    char a8[0x40 - 0x08];               // 0x08
    char a40[8];                        // 0x40
};

// 0x0000000141480940
void sub_0000000141480940(D2Object141480940Strc* pObject, D2Visitor141480940Strc* pVisitor)
{
    pVisitor->Visit(pObject->a40, pObject->a8);
}
