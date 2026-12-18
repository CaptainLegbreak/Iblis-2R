bool sub_000000014008D4B0();   // 0x000000014008D4B0
// D2RLoader redirected this call to D2RCore (0x143E2B592); the original callee is unknown, so it has no marker.
void sub_0000000143E2B592_Unknown(char nMode);

// 0x000000014011C220
void sub_000000014011C220()
{
    if (sub_000000014008D4B0())
    {
        sub_0000000143E2B592_Unknown(2);
    }
}
