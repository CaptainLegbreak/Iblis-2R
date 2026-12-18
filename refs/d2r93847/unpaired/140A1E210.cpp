// Fog save file (D2R-only): stores the pointer it is given at +0x60.

struct sub_0000000140A1E210_SaveFile
{
    char _unk0x00[0x60];
    void* pField60;                                  // +0x60
};

// 0x0000000140A1E210
void sub_0000000140A1E210(sub_0000000140A1E210_SaveFile* pSaveFile, void* pValue)
{
    pSaveFile->pField60 = pValue;
}
