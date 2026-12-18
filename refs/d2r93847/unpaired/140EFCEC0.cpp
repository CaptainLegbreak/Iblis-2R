// Sort predicate: true when 0x140F0EDF0's value for the first argument is less than for the second. Written from the
// disassembly.

float sub_0000000140F0EDF0(void* pObject);   // 0x0000000140F0EDF0
// iblis: differs the predicate passes each compared object in rcx

// 0x0000000140EFCEC0
bool sub_0000000140EFCEC0(void* pLeft, void* pRight)
{
    return sub_0000000140F0EDF0(pLeft) < sub_0000000140F0EDF0(pRight);
}
