// The time from 0x14122C310 divided by 1000000000. Written from the disassembly.

unsigned long long sub_000000014122C310();   // 0x000000014122C310

// 0x0000000141816F80
long long sub_0000000141816F80()
{
    return static_cast<long long>(sub_000000014122C310()) / 1000000000;
}
