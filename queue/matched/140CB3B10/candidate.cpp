struct Target_0000000140CB3B10
{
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

struct Object_0000000140CB3B10
{
    char aUnk000[0x1B0];
    String_0000000140CB3B10 tText;        // 0x1B0
    char aUnk1C0[0x1D8 - 0x1C0];
    Target_0000000140CB3B10* pTarget;     // 0x1D8
};

void sub_0000000140675870();   // 0x0000000140675870
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
void sub_00000001406770C0(Target_0000000140CB3B10* pTarget);   // 0x00000001406770C0
void sub_0000000140CB3FB0(Object_0000000140CB3B10* pThis);   // 0x0000000140CB3FB0

// Clears the text, copies the empty text to the target's name, refreshes the target, then finishes the reset.
// 0x0000000140CB3B10
void sub_0000000140CB3B10(Object_0000000140CB3B10* pThis)
{
    sub_0000000140675870();
    pThis->tText.Clear();
    Target_0000000140CB3B10* pTarget = pThis->pTarget;
    sub_0000000140069E00(pTarget->tName, pThis->tText.pText, 0);
    sub_00000001406770C0(pTarget);
    sub_0000000140CB3FB0(pThis);
}
