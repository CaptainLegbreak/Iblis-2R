// When the flag at 0x141EBE4B7 is set, runs the extra step first; then hands the object at +0x598 on.

struct StepTarget;

struct StepHolder
{
    char unk0x000[0x598];       // 0x000
    StepTarget* pTarget;        // 0x598
};

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
void sub_0000000140CD13C0(StepHolder* pHolder);   // 0x0000000140CD13C0
void sub_000000014067FF80(StepTarget* pTarget);   // 0x000000014067FF80

// 0x0000000140CD1380
void sub_0000000140CD1380(StepHolder* pHolder)
{
    if (g_0000000141EBE4B7)
    {
        sub_0000000140CD13C0(pHolder);
    }

    if (pHolder->pTarget)
    {
        sub_000000014067FF80(pHolder->pTarget);
    }
}
