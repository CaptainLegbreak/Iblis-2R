unsigned int sub_00000001403A5480();   // 0x00000001403A5480
// iblis: differs this caller uses the result in eax (or eax,2), so it returns a value; the other unit discards it

// 0x00000001403A56F0
unsigned int sub_00000001403A56F0()
{
    return sub_00000001403A5480() | 2;
}
