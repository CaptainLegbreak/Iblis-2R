struct sub_0000000141ABB670_Source
{
    virtual void Virtual0();
    virtual void* Virtual1(void* pResult);
};

sub_0000000141ABB670_Source* sub_0000000141ABA6B0(void* pObject);   // 0x0000000141ABA6B0

// 0x0000000141ABB670
void* sub_0000000141ABB670(void* pObject, void* pResult)
{
    sub_0000000141ABA6B0(pObject)->Virtual1(pResult);
    return pResult;
}
