// Whether 0x14170B730 reports a non-zero byte for its two arguments and a null third.

unsigned char sub_000000014170B730(void* pArg0, void* pArg1, void* pArg2);   // 0x000000014170B730

// 0x000000014170DBA0
bool sub_000000014170DBA0(void* pArg0, void* pArg1)
{
    return sub_000000014170B730(pArg0, pArg1, nullptr) != 0;
}
