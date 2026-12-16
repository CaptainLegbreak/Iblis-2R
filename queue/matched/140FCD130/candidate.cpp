struct Store_140FCB000
{
    unsigned char aUnknown00[0x30];
    unsigned char aItems[1];
};
extern Store_140FCB000 g_0000000142091C90;   // 0x0000000142091C90

struct Matrix_140FCD130
{
    float m[16];
};

struct Sink_140FCD130
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08();
    virtual void Write(Matrix_140FCD130* pValue, void* pArg, void* pContext);   // 0x48
};

struct Owner_140FCD130
{
    unsigned char aUnknown00[0x18];
    Sink_140FCD130* pSink;        // 0x18
    Store_140FCB000* pStore;      // 0x20
};

// Hands a copy of the stored 4x4 value (or the default one) to the sink; false when there is no sink.
// 0x0000000140FCD130
bool sub_0000000140FCD130(Owner_140FCD130* pOwner, void* pContext, void* pArg)
{
    Sink_140FCD130* pSink = pOwner->pSink;
    if (!pSink)
        return false;
    Store_140FCB000* pStore = pOwner->pStore ? pOwner->pStore : &g_0000000142091C90;
    Matrix_140FCD130 tValue = *(Matrix_140FCD130*)pStore;
    pSink->Write(&tValue, pArg, pContext);
    return true;
}
