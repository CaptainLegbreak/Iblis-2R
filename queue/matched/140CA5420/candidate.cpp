struct D2Target140CA5420Strc
{
    virtual void Virtual00();
    virtual void Virtual01(void* p1, void* p2);
};

struct D2Object140CA5420Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

// 0x0000000140CA5420
void sub_0000000140CA5420(D2Object140CA5420Strc* pObject, D2Target140CA5420Strc* pTarget)
{
    pTarget->Virtual01(pObject->p8, nullptr);
}
