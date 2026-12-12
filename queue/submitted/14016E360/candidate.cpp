struct sub_000000014016E360_Object
{
    virtual void Unk00(int nFlags);         // 0x00
    virtual void Unk08(void** ppValue);     // 0x08

    void* pUnk08;                           // 0x08
    bool bActive;                           // 0x10
    void* pValue;                           // 0x18
};

// 0x000000014016E360
void sub_000000014016E360(sub_000000014016E360_Object* pThis)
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
