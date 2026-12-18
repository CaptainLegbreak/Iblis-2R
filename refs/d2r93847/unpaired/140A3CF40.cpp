// True when the two blocks compare equal over the given length (0x1412DE928).

int sub_00000001412DE928(const void* pLeft, const void* pRight, unsigned long long nLength);   // 0x00000001412DE928

// 0x0000000140A3CF40
bool sub_0000000140A3CF40(const void* pLeft, const void* pRight, unsigned int nLength)
{
    return sub_00000001412DE928(pLeft, pRight, nLength) == 0;
}
