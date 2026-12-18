// The int that 0x1402EF120 returns a pointer to.

int* sub_00000001402EF120(void* pObject);   // 0x00000001402EF120

// 0x0000000140351D80
int sub_0000000140351D80(void* pObject)
{
    return *sub_00000001402EF120(pObject);
}
