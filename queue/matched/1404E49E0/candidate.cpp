// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName, 0xCBF29CE484222325ull);
}

struct Payload_1404E49E0
{
    char pad0[0x10];
    int nRepeat;                            // 0x10
};
struct Message_1404E49E0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    Payload_1404E49E0* pPayload;            // 0x10
};
struct UI
{
    char pad0[0xB8];
    bool pending;                           // 0xB8
};
struct Game_140683CB0
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void OnMessage(Message_1404E49E0* pMessage);   // 0x20
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern Game_140683CB0* g_0000000141EF6968;  // 0x0000000141EF6968
bool sub_00000001400BD230(bool bFlag);   // 0x00000001400BD230
void sub_0000000140684ED0(Game_140683CB0* pListener);   // 0x0000000140684ED0

struct Screen_1404E49E0
{
    char pad0[0x1B4];
    int nTips;                              // 0x1B4

    void sub_00000001404E4CC0();   // 0x00000001404E4CC0
    void sub_0000000140675550(Message_1404E49E0* pMessage);   // 0x0000000140675550
    void sub_00000001404E49E0(Message_1404E49E0* pMessage);
};

// A fresh controller action or a text tooltip opens the next tip; anything else goes to the base handler.
// 0x00000001404E49E0
void Screen_1404E49E0::sub_00000001404E49E0(Message_1404E49E0* pMessage)
{
    Payload_1404E49E0* pPayload = pMessage->pPayload;
    if ((pMessage->nTarget == HashName("InputMessage")
            && pMessage->nAction == HashName("ControllerActionBegin")
            && !pPayload->nRepeat)
        || (pMessage->nTarget == HashName("TutorialTip")
            && pMessage->nAction == HashName("NextTooltip"))) {
        ++nTips;
        sub_00000001404E4CC0();
        if (g_0000000141EF6910)
            g_0000000141EF6910->pending = true;
        return;
    }
    sub_0000000140675550(pMessage);
}
