struct sub_0000000141BD7420_Base
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void* Virtual3();
};

void* sub_0000000141C03DB0(void* pObject);   // 0x0000000141C03DB0

// Reaches the virtual base through the vbtable pointer at this-0x58.
// 0x0000000141BD7420
void* sub_0000000141BD7420(char* pThis)
{
    char* pBase = pThis - 0x58;
    pBase += *(int*)(*(char**)(pThis - 0x58) + 4);
    return sub_0000000141C03DB0(((sub_0000000141BD7420_Base*)pBase)->Virtual3());
}
