struct Child_140DB2630
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual int Update(float fFirst, float fSecond);   // slot 0x90
};
struct Owner_140DB2630
{
    char pad[0xC0];
    int nChildCount;   // 0xC0
    char padC4[0xC8 - 0xC4];
    Child_140DB2630* aChildren[1];   // 0xC8
};

// Passes both values to every child's slot 0x90 and returns the last child's result (0 with no children).
// 0x0000000140DB2630
int sub_0000000140DB2630(Owner_140DB2630* pThis, float fFirst, float fSecond)
{
    int nResult = 0;
    for (int i = 0; i < pThis->nChildCount; i++)
    {
        nResult = pThis->aChildren[i]->Update(fFirst, fSecond);
    }
    return nResult;
}
