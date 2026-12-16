struct Child_140DB2200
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
    virtual int Handle(unsigned int nFlags);        // 0x140
    virtual void Notify(unsigned int nFlags);       // 0x148
};

struct Object_140DB2200
{
    char aUnk00[0x38];                          // 0x00
    Child_140DB2200* pMain;                     // 0x38
    char aUnk40[0x80];                          // 0x40
    int nChildren;                              // 0xC0
    int nPadC4;                                 // 0xC4
    Child_140DB2200* aChildren[1];              // 0xC8
};

struct StepOwner;
int sub_0000000140DE12E0(StepOwner* pOwner);   // 0x0000000140DE12E0

// 0x0000000140DB2200
void sub_0000000140DB2200(Object_140DB2200* pObject, unsigned int nFlags)
{
    if (sub_0000000140DE12E0((StepOwner*)pObject))
        return;
    if (pObject->pMain->Handle(nFlags))
        return;
    for (int i = 0; i < pObject->nChildren; ++i)
        pObject->aChildren[i]->Notify(nFlags & ~7u);
}
