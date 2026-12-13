struct Object_1406B1C20
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26();
    virtual void SetMode(int nMode);
    char pad_8[0xE0 - 8];
    int nState;
};

struct Event_1406B1C20
{
    char pad_0[0x10];
    int nType;
};

struct Flags_1406B1C20
{
    char pad_0[0xB8];
    char bDirty;
};
extern Flags_1406B1C20* g_0000000141EF6910;   // 0x0000000141EF6910

// Maps an event to a mode for the current state, applies it and marks the global state dirty.
// 0x00000001406B1C20
void sub_00000001406B1C20(Object_1406B1C20* pThis, Event_1406B1C20* pEvent)
{
    int nMode;
    int nState = pThis->nState;
    if (nState == 2)
    {
        int nType = pEvent->nType;
        if (nType == 0xF)
            nMode = 0;
        else if (nType == 0x10)
            nMode = 1;
        else
            return;
    }
    else if (nState == 1)
    {
        int nType = pEvent->nType;
        if (nType == 0x11)
            nMode = 2;
        else if (nType == 0x12)
            nMode = 3;
        else
            return;
    }
    else
        return;
    pThis->SetMode(nMode);
    if (g_0000000141EF6910)
        g_0000000141EF6910->bDirty = 1;
}
