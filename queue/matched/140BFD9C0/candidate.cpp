struct D2Target140BFD9C0Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04(void* p1, void* p2, void* p3, bool b4);
};

struct D2Object140BFD9C0Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    D2Target140BFD9C0Strc* pTarget;     // 0x10
};

// 0x0000000140BFD9C0
void sub_0000000140BFD9C0(D2Object140BFD9C0Strc* pObject, void* p1, void* p2, void* p3, bool b4)
{
    pObject->pTarget->Virtual04(p1, p2, p3, b4);
}
