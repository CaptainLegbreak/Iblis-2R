struct Source_1407B2EA0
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

bool sub_000000014075BA50(const char* szName, char* szBuffer, unsigned int nBufferSize);   // 0x000000014075BA50

// 0x00000001407B2EA0
void sub_00000001407B2EA0(Source_1407B2EA0* pSource)
{
    if (pSource->bBuffered)
    {
        sub_000000014075BA50((const char*)pSource->pTarget, (char*)pSource->aBuffer, 0x20);
        return;
    }
    pSource->nValue = pSource->Slot3();
}
