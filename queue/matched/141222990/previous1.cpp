struct IMessage141222990
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message141222990
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage141222990* pField;
    IMessage141222990** ppElements;
    int nElements;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message141222990* g_0000000141E0FF70;   // 0x0000000141E0FF70

// Whether the present sub-message and every element of the repeated message field is initialized (falling back to
// the default instance's sub-message); the elements are checked last to first.
// 0x0000000141222990
bool sub_0000000141222990(Message141222990* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage141222990* pField = pMessage->pField ? pMessage->pField : g_0000000141E0FF70->pField;
        if (!pField->IsInitialized())
        {
            return false;
        }
    }
    for (long long i = pMessage->nElements - 1; i >= 0; --i)
    {
        if (!pMessage->ppElements[i]->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
