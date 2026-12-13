struct sub_0000000140D35420_Child
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Unknown20() = 0;
    virtual void Unknown28() = 0;
    virtual void Unknown30() = 0;
    virtual void Update() = 0;

    unsigned char aUnknown08[0x48];
    bool bEnabled;
};

struct sub_0000000140D35420_Object
{
    unsigned char aUnknown00[0x58];
    sub_0000000140D35420_Child** pChildren;
    unsigned long long nChildren;
};

void sub_00000001406552F0(sub_0000000140D35420_Object* pObject);   // 0x00000001406552F0

// 0x0000000140D35420
void sub_0000000140D35420(sub_0000000140D35420_Object* pObject)
{
    sub_00000001406552F0(pObject);
    for (sub_0000000140D35420_Child** ppChild = pObject->pChildren, **ppEnd = ppChild + pObject->nChildren; ppChild != ppEnd; ++ppChild)
    {
        sub_0000000140D35420_Child* pChild = *ppChild;
        if (pChild->bEnabled)
        {
            pChild->Update();
        }
    }
}
