// True when the pointer global 0x142A9A410 is set.

extern void* g_0000000142A9A410;   // 0x0000000142A9A410

// 0x00000001402ED600
bool sub_00000001402ED600()
{
    return g_0000000142A9A410 != nullptr;
}
