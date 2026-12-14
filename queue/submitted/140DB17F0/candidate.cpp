// Stores the value (rejecting anything below -1 with 0x25) and passes it to every child through slot 42.
struct Child_140DB17F0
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
    virtual void Slot40(); virtual void Slot41();
    virtual void SetValue(int nValue);
};
struct Object_140DB17F0
{
    char unk0x00[0x4C];
    int nValue;   // 0x4C
    char unk0x50[0xE8 - 0x50];
    int nChildren;   // 0xE8
    int unk0xEC;
    Child_140DB17F0* aChildren[1];   // 0xF0
};

// 0x0000000140DB17F0
int sub_0000000140DB17F0(Object_140DB17F0* pThis, int nValue)
{
    if (nValue >= -1)
    {
        pThis->nValue = nValue;
        for (int i = 0; i < pThis->nChildren; ++i)
            pThis->aChildren[i]->SetValue(nValue);
        return 0;
    }
    return 0x25;
}
