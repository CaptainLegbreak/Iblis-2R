struct IListener_140D601B0
{
    virtual void Slot0();
    virtual void Notify();
};

struct Owner_140D601B0
{
    char pad0[0x138];
    IListener_140D601B0* pListener;   // 0x138
};

struct Handle_140D601B0
{
    Owner_140D601B0* pOwner;   // 0x00
};

// 0x0000000140D601B0
int sub_0000000140D601B0(Handle_140D601B0* pHandle)
{
    int nResult = 0x24;
    if (Owner_140D601B0* pOwner = pHandle->pOwner)
    {
        if (pOwner->pListener)
            pOwner->pListener->Notify();
        nResult = 0;
    }
    return nResult;
}
