struct sub_0000000141384D50_Handler
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Handle(int nId, unsigned short nKind, void* pData, unsigned long long nSize);
};

struct sub_0000000141384D50_Owner
{
    char _000[0x210];
    sub_0000000141384D50_Handler tHandler;
};

struct sub_0000000141384D50_Closure
{
    void* p00;
    sub_0000000141384D50_Owner* pOwner;
};

struct sub_0000000141384D50_Span
{
    void* pData;
    unsigned long long nSize;
};

// 0x0000000141384D50
bool sub_0000000141384D50(sub_0000000141384D50_Closure* pClosure, int& nId, unsigned short& nKind, sub_0000000141384D50_Span& tSpan)
{
    pClosure->pOwner->tHandler.Handle(nId, nKind, tSpan.pData, tSpan.nSize);
    return true;
}
