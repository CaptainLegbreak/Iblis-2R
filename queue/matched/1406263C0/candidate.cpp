void* sub_000000014062A830();   // 0x000000014062A830
void* sub_0000000140579C20();   // 0x0000000140579C20

// 0x00000001406263C0
void* sub_00000001406263C0(unsigned long long nIndex)
{
    void* aObjects[2];
    aObjects[0] = sub_000000014062A830();
    aObjects[1] = sub_0000000140579C20();
    return aObjects[nIndex];
}
