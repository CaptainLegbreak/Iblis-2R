struct D2Target140D28060Strc
{
    virtual void Virtual00();
    virtual void Virtual01(void* p1, void* p2);
};

struct D2Object140D28060Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

// 0x0000000140D28060
void sub_0000000140D28060(D2Object140D28060Strc* pObject, D2Target140D28060Strc* pTarget)
{
    pTarget->Virtual01(pObject->p8, nullptr);
}
