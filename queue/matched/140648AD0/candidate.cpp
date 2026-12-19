// Runs sub_000000014085BA30 once for slot 0 and twice for each of slots 1 to 12.
struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

// 0x0000000140648AD0
void sub_0000000140648AD0()
{
    for (int i = 0; i <= 12; i++)
    {
        sub_000000014085BA30();
        if (i)
            sub_000000014085BA30();
    }
}
