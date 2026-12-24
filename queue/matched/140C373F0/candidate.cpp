struct Panel_140607800
{
    void sub_0000000140607800();   // 0x0000000140607800
    char aUnk00[0x88];
    char tName[1];   // 0x88
};

struct String_0000000140C373F0
{
    char* pText;
    unsigned long long nLength;
    void Clear()
    {
        pText[0] = 0;
        nLength = 0;
    }
};

struct Panel_140C37830
{
    char aUnk000[0x1B0];
    String_0000000140C373F0 tText;        // 0x1B0
    char aUnk1C0[0x1D8 - 0x1C0];
    Panel_140607800* pTarget;     // 0x1D8
};

void sub_0000000140605FC0();   // 0x0000000140605FC0
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_0000000140C37830(Panel_140C37830* pThis);   // 0x0000000140C37830

// Clears the text, copies the empty text to the target's name, refreshes the target, then finishes the reset.
// 0x0000000140C373F0
void sub_0000000140C373F0(Panel_140C37830* pThis)
{
    sub_0000000140605FC0();
    pThis->tText.Clear();
    Panel_140607800* pTarget = pThis->pTarget;
    ((String_1400357E0*)(pTarget->tName))->assign(pThis->tText.pText, 0);
    pTarget->sub_0000000140607800();
    sub_0000000140C37830(pThis);
}
