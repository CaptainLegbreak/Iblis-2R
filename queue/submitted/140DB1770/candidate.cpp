// Runs the base handler first; when it declines (returns 0), passes the value to every child through slot 40.
struct Child_140DB1770
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Notify(int nValue);
};
struct Object_140DB1770
{
    char unk0x00[0xE8];
    int nChildren;   // 0xE8
    int unk0xEC;
    Child_140DB1770* aChildren[1];   // 0xF0
};
int sub_0000000140D942A0(Object_140DB1770* pThis, int nValue);   // 0x0000000140D942A0

// 0x0000000140DB1770
int sub_0000000140DB1770(Object_140DB1770* pThis, int nValue)
{
    int nResult = sub_0000000140D942A0(pThis, nValue);
    if (nResult)
    {
        return nResult;
    }
    for (int i = 0; i < pThis->nChildren; ++i)
    {
        pThis->aChildren[i]->Notify(nValue);
    }
    return 0;
}
