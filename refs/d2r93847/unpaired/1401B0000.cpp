// Missile.cpp: when there is no target, runs 0x1400F3EB0 and returns 1; otherwise returns 0.

void sub_00000001400F3EB0(void* pArg);   // 0x00000001400F3EB0

// 0x00000001401B0000
int sub_00000001401B0000(void* pArg, void* pTarget)
{
    if (!pTarget)
    {
        sub_00000001400F3EB0(pArg);
        return 1;
    }

    return 0;
}
