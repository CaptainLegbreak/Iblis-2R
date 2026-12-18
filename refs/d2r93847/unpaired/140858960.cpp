// Whether the pointer at +0x00 (when 0x140846210 says so) or the one at +0x08 is set. Written from the
// disassembly.

struct sub_0000000140858960_Self
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08
};

bool sub_0000000140846210();   // 0x0000000140846210

// 0x0000000140858960
bool sub_0000000140858960(sub_0000000140858960_Self* pSelf)
{
    if (sub_0000000140846210())
    {
        return pSelf->pFirst != nullptr;
    }

    return pSelf->pSecond != nullptr;
}
