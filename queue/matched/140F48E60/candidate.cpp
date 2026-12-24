struct Store_140F46D30
{
    unsigned char aUnknown00[0x30];
    unsigned char aItems[1];
};
extern Store_140F46D30 g_0000000141FA2680;   // 0x0000000141FA2680

struct Matrix_140F48E60
{
    float m[16];
};

struct Sink_140F48E60
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08();
    virtual void Write(Matrix_140F48E60* pValue, void* pArg, void* pContext);   // 0x48
};

struct Owner_140F48E60
{
    unsigned char aUnknown00[0x18];
    Sink_140F48E60* pSink;        // 0x18
    Store_140F46D30* pStore;      // 0x20
};

// Hands a copy of the stored 4x4 value (or the default one) to the sink; false when there is no sink.
// 0x0000000140F48E60
bool sub_0000000140F48E60(Owner_140F48E60* pOwner, void* pContext, void* pArg)
{
    Sink_140F48E60* pSink = pOwner->pSink;
    if (!pSink)
        return false;
    Store_140F46D30* pStore = pOwner->pStore ? pOwner->pStore : &g_0000000141FA2680;
    Matrix_140F48E60 tValue = *(Matrix_140F48E60*)pStore;
    pSink->Write(&tValue, pArg, pContext);
    return true;
}
