struct sub_0000000141B57410_Source
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2(void* pResult);
};

struct sub_0000000141B57410_Object
{
    void* pOwner;                                    // +0x00
    sub_0000000141B57410_Source* pSource;            // +0x08
    char tValue[0x8];                                // +0x10
};

// Constructor written as a plain function.
// 0x0000000141B57410
sub_0000000141B57410_Object* sub_0000000141B57410(sub_0000000141B57410_Object* pObject, void* pOwner, sub_0000000141B57410_Source* pSource)
{
    pObject->pOwner = pOwner;
    pObject->pSource = pSource;
    pSource->Virtual2(pObject->tValue);
    return pObject;
}
