struct sub_0000000140662F90_Record
{
    char _unk0x00[0xD8];
    void* pValue;                                    // +0xD8
};

sub_0000000140662F90_Record* sub_0000000140662DC0(void* pArg);   // 0x0000000140662DC0

// 0x0000000140662F90
void* sub_0000000140662F90(void* pArg)
{
    sub_0000000140662F90_Record* pRecord = sub_0000000140662DC0(pArg);
    if (pRecord)
    {
        return pRecord->pValue;
    }

    return nullptr;
}
