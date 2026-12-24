// 0x00000001407001E0
bool sub_00000001407001E0(char* pLeft, char* pRight)
{
    return *(short*)(pLeft + 0x30) < *(short*)(pRight + 0x30);
}
