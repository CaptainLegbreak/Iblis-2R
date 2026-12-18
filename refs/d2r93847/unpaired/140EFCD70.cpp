// Sort predicate: true when 0x140F0F070's value for the first argument is less than for the second. Written from the
// disassembly.

float sub_0000000140F0F070(void* pObject);   // 0x0000000140F0F070

// 0x0000000140EFCD70
bool sub_0000000140EFCD70(void* pLeft, void* pRight)
{
    return sub_0000000140F0F070(pLeft) < sub_0000000140F0F070(pRight);
}
