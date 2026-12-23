struct Text_1407E5650;
bool sub_00000001407E5650(const Text_1407E5650& tA, const Text_1407E5650& tB);   // 0x00000001407E5650

struct Checker_1407F1660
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

// 0x00000001407F1660
bool sub_00000001407F1660(Checker_1407F1660* pThis, void* pFirst, void* pSecond, bool bFlag)
{
    if (sub_00000001407E5650(*(const Text_1407E5650*)pFirst, *(const Text_1407E5650*)pSecond))
        return true;
    if (pThis->Acquire(pFirst, pSecond, bFlag))
    {
        if (pThis->Release(pFirst, bFlag))
            return true;
        pThis->Release(pSecond, bFlag);
    }
    return false;
}
