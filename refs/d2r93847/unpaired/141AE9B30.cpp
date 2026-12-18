struct sub_0000000141AE9B30_Source
{
    virtual void Virtual0();
    virtual void* Virtual1(void* pResult);
};

sub_0000000141AE9B30_Source* sub_0000000141AE8C10(void* pObject);   // 0x0000000141AE8C10

// 0x0000000141AE9B30
void* sub_0000000141AE9B30(void* pObject, void* pResult)
{
    sub_0000000141AE8C10(pObject)->Virtual1(pResult);
    return pResult;
}
