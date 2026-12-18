// Looks the handle up (0x14159A050) and stores bit 1 of the found object's flags (+0x1C0) in *pResult. Written from
// the disassembly.

struct sub_0000000141588DA0_Impl
{
    char _unk0x000[0x1C0];
    unsigned int nFlags;                             // +0x1C0
};

int sub_000000014159A050(void* hHandle, sub_0000000141588DA0_Impl** ppObject);   // 0x000000014159A050

// 0x0000000141588D00
int sub_0000000141588D00(void* hHandle, bool* pResult)
{
    sub_0000000141588DA0_Impl* pObject;
    int nResult = sub_000000014159A050(hHandle, &pObject);
    if (nResult == 0)
    {
        *pResult = (pObject->nFlags >> 1) & 1;
        nResult = 0;
    }
    return nResult;
}
