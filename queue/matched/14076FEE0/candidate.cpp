// 0x000000014076FEE0
bool sub_000000014076FEE0(char* pLeft, char* pRight)
{
    return *(short*)(pLeft + 0x30) < *(short*)(pRight + 0x30);
}
