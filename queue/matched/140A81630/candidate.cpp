int sub_0000000140A68A10(void* p, int n); // 0x0000000140A68A10

// 0x0000000140A81630
bool sub_0000000140A81630(void* p, const int* pPair)
{
    return sub_0000000140A68A10(p, pPair[0]) == pPair[1];
}
