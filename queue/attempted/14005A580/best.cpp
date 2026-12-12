struct ThreadState
{
    ThreadState();
    int nValue;
};

thread_local ThreadState gtState;

// 0x000000014005A580
void sub_000000014005A580()
{
    gtState.nValue = 0;
}
