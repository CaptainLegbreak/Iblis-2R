// Forwards two floats to every child's slot 33 (+0x108) and returns the last child's result (0 with no children).
struct Child_140DB3640
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32();
    virtual int Apply(float fX, float fY);      // 0x108
};
struct Owner_140DB3640
{
    char aUnk00[0xC0];
    int nChildren;                              // 0xC0
    char aUnkC4[0x4];
    Child_140DB3640* apChildren[1];             // 0xC8
};

// 0x0000000140DB3640
int sub_0000000140DB3640(Owner_140DB3640* pOwner, float fX, float fY)
{
    int nResult = 0;
    for (int i = 0; i < pOwner->nChildren; ++i)
        nResult = pOwner->apChildren[i]->Apply(fX, fY);
    return nResult;
}
