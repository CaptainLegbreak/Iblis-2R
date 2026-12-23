struct Panel_1406770C0
{
    void sub_00000001406770C0();   // 0x00000001406770C0
    char aUnk00[0x88];
    char tName[1];   // 0x88
};

struct String_0000000140CB3B10
{
    char* pText;
    unsigned long long nLength;
    void Clear()
    {
        pText[0] = 0;
        nLength = 0;
    }
};

struct Panel_140CB3FB0
{
    char aUnk000[0x1B0];
    String_0000000140CB3B10 tText;        // 0x1B0
    char aUnk1C0[0x1D8 - 0x1C0];
    Panel_1406770C0* pTarget;     // 0x1D8
};

void sub_0000000140675870();   // 0x0000000140675870
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_0000000140CB3FB0(Panel_140CB3FB0* pThis);   // 0x0000000140CB3FB0

// Clears the text, copies the empty text to the target's name, refreshes the target, then finishes the reset.
// 0x0000000140CB3B10
void sub_0000000140CB3B10(Panel_140CB3FB0* pThis)
{
    sub_0000000140675870();
    pThis->tText.Clear();
    Panel_1406770C0* pTarget = pThis->pTarget;
    ((String_140035890*)(pTarget->tName))->assign(pThis->tText.pText, 0);
    pTarget->sub_00000001406770C0();
    sub_0000000140CB3FB0(pThis);
}
