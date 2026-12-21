struct sub_0000000140823E40_Pipe;

void* sub_0000000140170F10();   // 0x0000000140170F10
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs the verified body ends in a tail call to the second stage, whose int result is returned; callers test it
void sub_000000014065AC80();   // 0x000000014065AC80
char* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs this caller reads the returned global state block (+0x126370), as other units that declare char* do

extern void* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
extern bool g_0000000141DEAAD8;   // 0x0000000141DEAAD8

struct Flagged_0000000140D2A490
{
    char unk0x000[0x160];
    bool b160;                              // 0x160
};

struct Child_0000000140D2A490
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

struct Screen_0000000140D2A490
{
    char unk0x00[0x58];
    Child_0000000140D2A490** pChildren;     // 0x58
    unsigned long long nChildren;           // 0x60
};

// Leaves the screen: flushes the pipe, clears the pending selection, then refreshes every visible child.
// 0x0000000140D2A490
void sub_0000000140D2A490(Screen_0000000140D2A490* pScreen)
{
    if (sub_0000000140823E40((sub_0000000140823E40_Pipe*)sub_0000000140170F10()))
        sub_000000014065AC80();
    sub_000000014085BA30();
    g_0000000141DEAAD0 = nullptr;
    g_0000000141DEAAD8 = false;
    Flagged_0000000140D2A490** ppFlagged = *(Flagged_0000000140D2A490***)(sub_000000014085BA30() + 0x126370);
    if (ppFlagged)
        (*ppFlagged)->b160 = false;
    for (Child_0000000140D2A490** p = pScreen->pChildren, ** pEnd = pScreen->pChildren + pScreen->nChildren; p != pEnd; ++p)
    {
        if ((*p)->bVisible)
            (*p)->Refresh();
    }
}
