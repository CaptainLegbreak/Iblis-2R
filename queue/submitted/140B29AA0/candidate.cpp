// Sets the limit at +0x140 when it does not exceed the object's maximum (virtual slot 6).
struct LimitedObject_140B29AA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned long long GetMaximum();

    char unk0x008[0x138];               // 0x008
    unsigned long long nLimit;          // 0x140
};

// 0x0000000140B29AA0
bool sub_0000000140B29AA0(LimitedObject_140B29AA0* pObject, unsigned long long nLimit)
{
    if (nLimit <= pObject->GetMaximum())
    {
        pObject->nLimit = nLimit;
        return true;
    }
    return false;
}
