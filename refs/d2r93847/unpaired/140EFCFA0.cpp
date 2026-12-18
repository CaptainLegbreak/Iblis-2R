// Sort predicate: true when 0x140F0EB30's value for the first argument is less than for the second. Written from the
// disassembly.

float sub_0000000140F0EB30(void* pObject);   // 0x0000000140F0EB30

// 0x0000000140EFCFA0
bool sub_0000000140EFCFA0(void* pLeft, void* pRight)
{
    return sub_0000000140F0EB30(pLeft) < sub_0000000140F0EB30(pRight);
}
