struct Range_1414678A0
{
    const char* pBegin;
    const char* pEnd;
};

struct Obj_1414678A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7(const char* pBegin, long long nLength);
};

// 0x00000001414678A0
void sub_00000001414678A0(Obj_1414678A0* pThis, Range_1414678A0* pRange)
{
    pThis->Slot7(pRange->pBegin, pRange->pEnd - pRange->pBegin);
}
