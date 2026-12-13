// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct IField
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message
{
    void* pVtbl;
    void* p8;
    unsigned int nHasBits;
    IField* p18;
    IField* p20;
};
extern Message* g_0000000141E0F920;   // 0x0000000141E0F920

// A generated protocol message's IsInitialized: checks the optional sub-message when it is present.
// 0x0000000141187DD0
bool sub_0000000141187DD0(Message* pMessage)
{
    if (pMessage->nHasBits & 1)
    {
        IField* pField = pMessage->p18 ? pMessage->p18 : g_0000000141E0F920->p18;
        if (!pField->IsInitialized())
            return false;
    }
    return true;
}
