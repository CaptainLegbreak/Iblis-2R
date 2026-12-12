unsigned int sub_00000001403FD730();   // 0x00000001403FD730
// iblis: differs this caller uses the result in eax (or eax,2), so it returns a value; the other unit discards it

// 0x00000001403FD9A0
unsigned int sub_00000001403FD9A0()
{
    return sub_00000001403FD730() | 2;
}
