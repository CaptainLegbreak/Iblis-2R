// iblis: std:c++17
struct Owner_140220730
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual bool IsValid(long long nHandle);
};

// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_00000001402203A0(Owner_140220730* pOwner, long long* pHandle);   // 0x00000001402203A0

// 0x0000000140220730
long long* sub_0000000140220730(Owner_140220730* pOwner, long long* pResult)
{
    long long nHandle;
    sub_00000001402203A0(pOwner, &nHandle);
    *pResult = pOwner->IsValid(nHandle) ? nHandle : -1;
    return pResult;
}
