struct sub_0000000140D17E00_Object
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void* pFirst, int nSecond, void* pThird, int nFourth, int nFifth, int nSixth);
};

// 0x0000000140D17E00
void sub_0000000140D17E00(sub_0000000140D17E00_Object* pObject, void* pUnused, void* pThird, int nFourth, int nFifth, int nSixth)
{
    pObject->Slot4(nullptr, 0, pThird, nFourth, nFifth, nSixth);
}
