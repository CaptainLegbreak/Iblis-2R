struct Listener_1405448E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void SetValue(float fValue);
};

struct Array_1405448E0
{
    Listener_1405448E0** ppItems;           // 0x00
    unsigned long long nCount;              // 0x08
};

// 0x00000001405448E0
void sub_00000001405448E0(const Array_1405448E0* pArray, const float* pValue)
{
    Listener_1405448E0** ppEnd = pArray->ppItems + pArray->nCount;
    for (Listener_1405448E0** ppItem = pArray->ppItems; ppItem != ppEnd; ++ppItem)
        (*ppItem)->SetValue(*pValue);
}
