struct D2Visitor14150EF80Strc
{
    virtual void Virtual00();
    virtual void Visit(void* p40, void* p8);
};

struct D2Object14150EF80Strc
{
    void* p0;                           // 0x00
    char a8[0x40 - 0x08];               // 0x08
    char a40[8];                        // 0x40
};

// 0x000000014150EF80
void sub_000000014150EF80(D2Object14150EF80Strc* pObject, D2Visitor14150EF80Strc* pVisitor)
{
    pVisitor->Visit(pObject->a40, pObject->a8);
}
