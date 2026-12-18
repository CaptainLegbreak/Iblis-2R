struct sub_0000000141ABB640_Source
{
    virtual void Virtual0();
    virtual void* Virtual1(void* pResult);
};

sub_0000000141ABB640_Source* sub_0000000141ABA680(void* pObject);   // 0x0000000141ABA680

// 0x0000000141ABB640
void* sub_0000000141ABB640(void* pObject, void* pResult)
{
    sub_0000000141ABA680(pObject)->Virtual1(pResult);
    return pResult;
}
