// Calls 0x140CE5EE0 with two null arguments (tail call).

void sub_0000000140CE5EE0(void* pArg0, void* pArg1);   // 0x0000000140CE5EE0

// 0x0000000140CE5ED0
void sub_0000000140CE5ED0()
{
    sub_0000000140CE5EE0(nullptr, nullptr);
}
