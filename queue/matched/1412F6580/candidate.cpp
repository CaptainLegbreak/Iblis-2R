struct sub_00000001412F6580_Handler
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Handle(int nId, unsigned short nKind, void* pData, unsigned long long nSize);
};

struct sub_00000001412F6580_Owner
{
    char _000[0x210];
    sub_00000001412F6580_Handler tHandler;
};

struct sub_00000001412F6580_Closure
{
    void* p00;
    sub_00000001412F6580_Owner* pOwner;
};

struct sub_00000001412F6580_Span
{
    void* pData;
    unsigned long long nSize;
};

// 0x00000001412F6580
bool sub_00000001412F6580(sub_00000001412F6580_Closure* pClosure, int& nId, unsigned short& nKind, sub_00000001412F6580_Span& tSpan)
{
    pClosure->pOwner->tHandler.Handle(nId, nKind, tSpan.pData, tSpan.nSize);
    return true;
}
