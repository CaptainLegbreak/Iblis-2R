unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

void* sub_00000001400AAAE0();   // 0x00000001400AAAE0
void* sub_00000001400AAC00();   // 0x00000001400AAC00
int sub_0000000140823E40(void* pSetting);   // 0x0000000140823E40
// iblis: differs this caller reads the returned int
void sub_00000001400A34A0();   // 0x00000001400A34A0

struct State_140158B10 { bool aShow[2]; };
extern State_140158B10* g_00000001419EB828;   // 0x00000001419EB828

struct Heap_1400A3320
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Message_1400A3320
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    void* pData;                            // 0x10
    bool bSet;                              // 0x18
    Message_1400A3320(unsigned long long t, unsigned long long a) : nTarget(t), nAction(a), pData(nullptr), bSet(true) {}
    ~Message_1400A3320()
    {
        if (pData)
            ((Heap_1400A3320*)g_0000000141A87F18)->Free(pData);
    }
};
struct UI_1400A3320
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Send(Message_1400A3320& tMessage);
};
extern UI_1400A3320* g_0000000141EF6910;   // 0x0000000141EF6910

inline void SendUI_1400A3320(Message_1400A3320&& tMessage)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(tMessage);
}

// Toggles showing items on the ground (or the alternate set): in toggle mode flips the flag, otherwise turns it on,
// refreshes, and in timed mode resets the matching items-panel timer.
// 0x00000001400A3320
void sub_00000001400A3320(bool bAlternate)
{
    unsigned char nMode = !bAlternate ? sub_0000000140823E40(sub_00000001400AAAE0()) : (unsigned char)sub_0000000140823E40(sub_00000001400AAC00());
    if (nMode == 1)
    {
        bool& bShow = g_00000001419EB828->aShow[bAlternate];
        bShow = !bShow;
        sub_00000001400A34A0();
        return;
    }
    g_00000001419EB828->aShow[bAlternate] = true;
    sub_00000001400A34A0();
    if (nMode == 2)
    {
        SendUI_1400A3320(!bAlternate
            ? Message_1400A3320{sub_00000001400649B0("howItemsPanelMessage", 0xaf640e4c86024182ull), sub_00000001400649B0("esetTimerFiltered", 0xaf640f4c86024335ull)}
            : Message_1400A3320{sub_00000001400649B0("howItemsPanelMessage", 0xaf640e4c86024182ull), sub_00000001400649B0("esetTimerUnfiltered", 0xaf640f4c86024335ull)});
    }
}
