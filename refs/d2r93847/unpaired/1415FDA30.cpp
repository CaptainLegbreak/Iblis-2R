// 0x00000001415FDA30  releases the handle at +0x14 (0x1415FD1F0) when it is set, then marks it unset (-1)
// D2R-only (unidentified class).

struct sub_00000001415FDA30_Object
{
    char _unk0x00[0x14];
    int nHandle;                                       // +0x14

    void sub_00000001415FD1F0(int nHandle);   // 0x00000001415FD1F0
    void sub_00000001415FDA30();
};

// 0x00000001415FDA30
void sub_00000001415FDA30_Object::sub_00000001415FDA30()
{
    if (nHandle != -1)
    {
        sub_00000001415FD1F0(nHandle);
    }
    nHandle = -1;
}
