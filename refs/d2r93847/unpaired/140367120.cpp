// The value 0x140A575F0 returns with its sign bit cleared.

unsigned int sub_0000000140A575F0(void* pObject);   // 0x0000000140A575F0

// 0x0000000140367120
unsigned int sub_0000000140367120(void* pObject)
{
    return sub_0000000140A575F0(pObject) & 0x7FFFFFFF;
}
