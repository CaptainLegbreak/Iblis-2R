unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

void* sub_0000000140099F10();   // 0x0000000140099F10
void* sub_000000014009A030();   // 0x000000014009A030
int sub_00000001407B2D20(void* pSetting);   // 0x00000001407B2D20
// iblis: differs this caller reads the returned int
void sub_0000000140092BA0();   // 0x0000000140092BA0

struct State_14012DB00 { bool aShow[2]; };
extern State_14012DB00* g_00000001418FC7B8;   // 0x00000001418FC7B8

struct Heap_140092A20
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18

struct Message_140092A20
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    void* pData;                            // 0x10
    bool bSet;                              // 0x18
    Message_140092A20(unsigned long long t, unsigned long long a) : nTarget(t), nAction(a), pData(nullptr), bSet(true) {}
    ~Message_140092A20()
    {
        if (pData)
            ((Heap_140092A20*)g_0000000141998D18)->Free(pData);
    }
};
struct UI_140092A20
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Send(Message_140092A20& tMessage);
};
extern UI_140092A20* g_0000000141E076A8;   // 0x0000000141E076A8

inline void SendUI_140092A20(Message_140092A20&& tMessage)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(tMessage);
}

// Toggles showing items on the ground (or the alternate set): in toggle mode flips the flag, otherwise turns it on,
// refreshes, and in timed mode resets the matching items-panel timer.
// 0x0000000140092A20
void sub_0000000140092A20(bool bAlternate)
{
    unsigned char nMode = !bAlternate ? sub_00000001407B2D20(sub_0000000140099F10()) : (unsigned char)sub_00000001407B2D20(sub_000000014009A030());
    if (nMode == 1)
    {
        bool& bShow = g_00000001418FC7B8->aShow[bAlternate];
        bShow = !bShow;
        sub_0000000140092BA0();
        return;
    }
    g_00000001418FC7B8->aShow[bAlternate] = true;
    sub_0000000140092BA0();
    if (nMode == 2)
    {
        SendUI_140092A20(!bAlternate
            ? Message_140092A20{sub_000000014005FAB0("howItemsPanelMessage", 0xaf640e4c86024182ull), sub_000000014005FAB0("esetTimerFiltered", 0xaf640f4c86024335ull)}
            : Message_140092A20{sub_000000014005FAB0("howItemsPanelMessage", 0xaf640e4c86024182ull), sub_000000014005FAB0("esetTimerUnfiltered", 0xaf640f4c86024335ull)});
    }
}
