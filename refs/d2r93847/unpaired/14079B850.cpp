// Sets the int at +0x22F68 of the settings buffer (0x140E21140) to 1.

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140

// 0x000000014079B850
void sub_000000014079B850()
{
    *reinterpret_cast<int*>(sub_0000000140E21140() + 0x22F68) = 1;
}
