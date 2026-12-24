struct IState140C22830
{
    virtual void Slot0();
    virtual int GetState();
};
struct Slot140BA7B60
{
    unsigned long long nTagged;

    IState140C22830* Get()
    {
        return (*(unsigned char*)&nTagged & 1) ? (IState140C22830*)(nTagged & ~1ull) : (IState140C22830*)this;
    }
};
struct Entry140BA7B60
{
    char _unk0x00[0x58];
    Slot140BA7B60 tState;
};
struct Record140C22830
{
    char _unk0x00[0x20];
    void* pKey;
};
Record140C22830* sub_0000000140BA7030(void* pThis);   // 0x0000000140BA7030
void* sub_0000000140BBF590(unsigned long long nKey);   // 0x0000000140BBF590

// Whether the looked-up entry's state is 1.
// 0x0000000140BA7B60
bool sub_0000000140BA7B60(void* pThis)
{
    Record140C22830* pRecord = sub_0000000140BA7030(pThis);
    if (!pRecord)
    {
        return false;
    }
    Entry140BA7B60* pEntry = ((Entry140BA7B60*)sub_0000000140BBF590((unsigned long long)pRecord->pKey));
    if (!pEntry)
    {
        return false;
    }
    int nState = 0;
    if (pEntry->tState.Get())
    {
        nState = pEntry->tState.Get()->GetState();
    }
    return nState == 1;
}
