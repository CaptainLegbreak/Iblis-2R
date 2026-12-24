struct Range_1413D9260
{
    const char* pBegin;
    const char* pEnd;
};

struct Obj_1413D9260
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

// 0x00000001413D9260
void sub_00000001413D9260(Obj_1413D9260* pThis, Range_1413D9260* pRange)
{
    pThis->Slot7(pRange->pBegin, pRange->pEnd - pRange->pBegin);
}
