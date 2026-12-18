struct sub_0000000141AE9BC0_Source
{
    virtual void Virtual0();
    virtual void* Virtual1(void* pResult);
};

sub_0000000141AE9BC0_Source* sub_0000000141AE8BE0(void* pObject);   // 0x0000000141AE8BE0

// 0x0000000141AE9BC0
void* sub_0000000141AE9BC0(void* pObject, void* pResult)
{
    sub_0000000141AE8BE0(pObject)->Virtual1(pResult);
    return pResult;
}
