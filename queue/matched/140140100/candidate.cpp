struct sub_0000000140140100_Object
{
    virtual void Unk00(int nFlags);         // 0x00
    virtual void Unk08(void** ppValue);     // 0x08

    void* pUnk08;                           // 0x08
    bool bActive;                           // 0x10
    void* pValue;                           // 0x18
};

// 0x0000000140140100
void sub_0000000140140100(sub_0000000140140100_Object* pThis)
{
    if (pThis->pValue)
    {
        void* pValue = pThis->pValue;
        pThis->Unk08(&pValue);
    }
    if (pThis->bActive)
    {
        pThis->Unk00(0);
    }
    pThis->bActive = false;
}
