struct Source_140823FC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual int Slot3();

    bool bBuffered;                 // 0x08
    int nValue;                     // 0x0C
    char aBuffer[0x20];             // 0x10
    char _pad30[0x48 - 0x30];
    void* pTarget;                  // 0x48
};

void sub_00000001407CC970(void* pTarget, void* pData, int nSize);   // 0x00000001407CC970

// 0x0000000140823FC0
void sub_0000000140823FC0(Source_140823FC0* pSource)
{
    if (pSource->bBuffered)
    {
        sub_00000001407CC970(pSource->pTarget, pSource->aBuffer, 0x20);
        return;
    }
    pSource->nValue = pSource->Slot3();
}
