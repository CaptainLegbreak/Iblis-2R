struct Listener_140DB2850
{
    virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03(); virtual void S04(); virtual void S05(); virtual void S06();
    virtual void S07(); virtual void S08(); virtual void S09(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13();
    virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20();
    virtual int Notify(int nEvent, void* pData, int nValue);
};
struct Owner_140DB2850 { char aUnk00[0xC0]; int nCount; char aUnkC4[4]; Listener_140DB2850* apListeners[1]; };
// 0x0000000140DB2850
int sub_0000000140DB2850(Owner_140DB2850* pOwner, int nEvent, void* pData, int nValue)
{
    int nResult = 0;
    for (int i = 0; i < pOwner->nCount; ++i)
        nResult = pOwner->apListeners[i]->Notify(nEvent, pData, nValue);
    return nResult;
}
