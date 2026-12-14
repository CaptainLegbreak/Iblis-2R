struct Device_140D99620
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
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual int Apply();        // 0x98
};

struct Group_140D99620
{
    char _unk000[0x88];
    int nCount;                         // 0x088
    Device_140D99620* apDevices[27];    // 0x090
    int nHeight;                        // 0x168
    int nWidth;                         // 0x16C
};

// 0x0000000140D99620
int sub_0000000140D99620(Group_140D99620* pThis, void* pUnused, int nWidth, int nHeight)
{
    int nResult = 0;
    if (!pThis->apDevices[0])
        return 0x24;
    pThis->nWidth = nWidth;
    pThis->nHeight = nHeight;
    for (int i = 0; i < pThis->nCount; ++i)
    {
        int nStatus = pThis->apDevices[i]->Apply();
        if (nResult == 0)
            nResult = nStatus;
    }
    return nResult;
}
