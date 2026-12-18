// D2R-only: a 0xC4-byte record's constructor: clears the block and the trailing count. Written from the disassembly.

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

struct Unk_1415AE200
{
    char tData[0xC0];   // +0x00
    int nCount;         // +0xC0

    Unk_1415AE200();
};

// 0x00000001415AE200
Unk_1415AE200::Unk_1415AE200()
{
    memset(tData, 0, sizeof(tData));
    nCount = 0;
}
