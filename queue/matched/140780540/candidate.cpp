struct Text_140774530;
bool sub_0000000140774530(const Text_140774530& tA, const Text_140774530& tB);   // 0x0000000140774530

struct Checker_140780540
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual bool Release(void* pItem, bool bFlag);                   // 0x60
    virtual void Slot68();
    virtual bool Acquire(void* pFirst, void* pSecond, bool bFlag);   // 0x70
};

// 0x0000000140780540
bool sub_0000000140780540(Checker_140780540* pThis, void* pFirst, void* pSecond, bool bFlag)
{
    if (sub_0000000140774530(*(const Text_140774530*)pFirst, *(const Text_140774530*)pSecond))
        return true;
    if (pThis->Acquire(pFirst, pSecond, bFlag))
    {
        if (pThis->Release(pFirst, bFlag))
            return true;
        pThis->Release(pSecond, bFlag);
    }
    return false;
}
