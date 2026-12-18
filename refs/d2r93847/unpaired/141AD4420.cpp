struct sub_0000000141AD4420_Source
{
    virtual void Virtual0();
    virtual void* Virtual1(void* pResult);
};

sub_0000000141AD4420_Source* sub_0000000141AD2850(void* pObject);   // 0x0000000141AD2850

// 0x0000000141AD4420
void* sub_0000000141AD4420(void* pObject, void* pResult)
{
    sub_0000000141AD2850(pObject)->Virtual1(pResult);
    return pResult;
}
