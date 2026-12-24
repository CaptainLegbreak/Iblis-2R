struct sub_00000001407B2D20_Pipe;

void* sub_0000000140142770();   // 0x0000000140142770
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs the verified body ends in a tail call to the second stage, whose int result is returned; callers test it
void sub_00000001405EB330();   // 0x00000001405EB330
char* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs this caller reads the returned global state block (+0x126370), as other units that declare char* do

extern void* g_0000000141CFB8C8;   // 0x0000000141CFB8C8
extern bool g_0000000141CFB8D0;   // 0x0000000141CFB8D0

struct Flagged_0000000140CA7850
{
    char unk0x000[0x160];
    bool b160;                              // 0x160
};

struct Child_0000000140CA7850
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Refresh();                 // slot 7
    char unk0x08[0x50 - 0x8];
    bool bVisible;                          // 0x50
};

struct Screen_0000000140CA7850
{
    char unk0x00[0x58];
    Child_0000000140CA7850** pChildren;     // 0x58
    unsigned long long nChildren;           // 0x60
};

// Leaves the screen: flushes the pipe, clears the pending selection, then refreshes every visible child.
// 0x0000000140CA7850
void sub_0000000140CA7850(Screen_0000000140CA7850* pScreen)
{
    if (sub_00000001407B2D20((sub_00000001407B2D20_Pipe*)sub_0000000140142770()))
        sub_00000001405EB330();
    sub_00000001407EA880();
    g_0000000141CFB8C8 = nullptr;
    g_0000000141CFB8D0 = false;
    Flagged_0000000140CA7850** ppFlagged = *(Flagged_0000000140CA7850***)(sub_00000001407EA880() + 0x126370);
    if (ppFlagged)
        (*ppFlagged)->b160 = false;
    for (Child_0000000140CA7850** p = pScreen->pChildren, ** pEnd = pScreen->pChildren + pScreen->nChildren; p != pEnd; ++p)
    {
        if ((*p)->bVisible)
            (*p)->Refresh();
    }
}
