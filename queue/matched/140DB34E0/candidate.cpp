struct D2InterfaceStrc
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20();
    virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48();
    virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70();
    virtual void v78(); virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void vA0(); virtual void vA8(); virtual void vB0(); virtual void vB8(); virtual void vC0();
    virtual void vC8(); virtual void vD0(); virtual void vD8(); virtual void vE0(); virtual void vE8();
    virtual void vF0(); virtual void vF8(); virtual void v100(); virtual void v108(); virtual void v110();
    virtual void v118(); virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void Refresh();   // 0x150
};

struct D2ObjectStrc
{
    char pad0x00[0x38];
    D2InterfaceStrc* pInterface;            // 0x38
    char pad0x40[0x1C];
    int nValue;                             // 0x5C
};

// Stores the value and asks the interface to refresh.
// 0x0000000140DB34E0
int sub_0000000140DB34E0(D2ObjectStrc* pObject, int nValue)
{
    pObject->nValue = nValue;
    pObject->pInterface->Refresh();
    return 0;
}
