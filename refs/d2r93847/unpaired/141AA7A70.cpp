// iblis: std:c++17
struct sub_0000000141AA7A70_Source
{
    virtual void Virtual0();
    virtual void* Virtual1(void* pResult);
};

sub_0000000141AA7A70_Source* sub_0000000141AA2D40(void* pObject);   // 0x0000000141AA2D40
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)

// 0x0000000141AA7A70
void* sub_0000000141AA7A70(void* pObject, void* pResult)
{
    sub_0000000141AA2D40(pObject)->Virtual1(pResult);
    return pResult;
}
