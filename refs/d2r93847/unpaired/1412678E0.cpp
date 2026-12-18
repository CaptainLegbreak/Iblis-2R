// Whether the header has the attribute "type" (0x141263DF0 finds it by name).

void* sub_0000000141263DF0(void* pHeader, const char* szName);   // 0x0000000141263DF0

// 0x00000001412678E0
bool sub_00000001412678E0(void* pHeader)
{
    return sub_0000000141263DF0(pHeader, "type") != nullptr;
}
