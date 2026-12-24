// Runs sub_00000001407EA880 once for slot 0 and twice for each of slots 1 to 12.
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

// 0x00000001405D9120
void sub_00000001405D9120()
{
    for (int i = 0; i <= 12; i++)
    {
        sub_00000001407EA880();
        if (i)
            sub_00000001407EA880();
    }
}
