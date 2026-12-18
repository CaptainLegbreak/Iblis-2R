// MonsterUnique.cpp: forwards to 0x14049D240 with 0 and mode 2 in front of the two ints.

void* sub_000000014049D240(void* pArg1, void* pArg2, void* pArg3, int nMode, int nArg5, int nArg6);   // 0x000000014049D240

// 0x0000000140498EB0
void* sub_0000000140498EB0(void* pArg1, void* pArg2, int nArg5, int nArg6)
{
    return sub_000000014049D240(pArg1, pArg2, nullptr, 2, nArg5, nArg6);
}
