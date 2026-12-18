// D2R-only (fmod4 file layer): forwards to the owned file with mode 1 and reports success as a BOOL. Written from
// the disassembly.

struct Unk_1415DA4D0
{
    void* pVtable;   // +0x00
    void* pFile;     // +0x08
};

int sub_00000001415B0460(void* pFile, void* pBuffer, int nMode, int nSize, void* pRead);   // 0x00000001415B0460

// 0x00000001415DA4D0
int sub_00000001415DA4D0(Unk_1415DA4D0* pThis, void* pBuffer, int nSize, void* pRead)
{
    return sub_00000001415B0460(pThis->pFile, pBuffer, 1, nSize, pRead) != 0;
}
