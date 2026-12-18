struct sub_0000000141AD4080_Source
{
    virtual void Virtual0();
    virtual void* Virtual1(void* pResult);
};

sub_0000000141AD4080_Source* sub_0000000141AD2820(void* pObject);   // 0x0000000141AD2820

// 0x0000000141AD4080
void* sub_0000000141AD4080(void* pObject, void* pResult)
{
    sub_0000000141AD2820(pObject)->Virtual1(pResult);
    return pResult;
}
