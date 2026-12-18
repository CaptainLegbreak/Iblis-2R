// Builds a stack object (first word 1) from the argument (0x141206C60) and hands it with the second argument to
// 0x1412082F0. Written from the disassembly.

struct sub_00000001412082B0_Temp
{
    unsigned long long nKind;                        // +0x00
    void* aFields[5];                                // +0x08
};

void sub_0000000141206C60(sub_00000001412082B0_Temp* pTemp, void* pArg);   // 0x0000000141206C60
void sub_00000001412082F0(sub_00000001412082B0_Temp* pTemp, void* pArg);   // 0x00000001412082F0

// 0x00000001412082B0
void sub_00000001412082B0(void* pFirst, void* pSecond)
{
    sub_00000001412082B0_Temp tTemp;
    tTemp.nKind = 1;
    sub_0000000141206C60(&tTemp, pFirst);
    sub_00000001412082F0(&tTemp, pSecond);
}
