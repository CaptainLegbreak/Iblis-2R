struct sub_0000000140B131E0_Checker
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual bool Check(void* pValue, unsigned int nIndex);
};

struct sub_0000000140B131E0_Object
{
    void* p00;
    sub_0000000140B131E0_Checker tChecker;
    char _10[0x50];
    unsigned int nMask;
};

// 0x0000000140B131E0
bool sub_0000000140B131E0(sub_0000000140B131E0_Object* pObject, void* pValue, unsigned int nIndex)
{
    if (nIndex <= 31 && (pObject->nMask & (1u << nIndex)) && pObject->tChecker.Check(pValue, nIndex))
    {
        return true;
    }

    return false;
}
