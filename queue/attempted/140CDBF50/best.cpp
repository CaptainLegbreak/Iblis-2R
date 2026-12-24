struct IListener_140CDBF50
{
    virtual void Slot0();
    virtual void Notify();
};

struct Owner_140CDBF50
{
    char pad0[0x138];
    IListener_140CDBF50* pListener;   // 0x138
};

struct Handle_140CDBF50
{
    Owner_140CDBF50* pOwner;   // 0x00
};

// 0x0000000140CDBF50
int sub_0000000140CDBF50(Handle_140CDBF50* pHandle)
{
    int nResult = 0x24;
    if (Owner_140CDBF50* pOwner = pHandle->pOwner)
    {
        if (pOwner->pListener)
            pOwner->pListener->Notify();
        nResult = 0;
    }
    return nResult;
}
