struct ExceptionRecord
{
    unsigned int nCode;
};

struct ExceptionPointers
{
    ExceptionRecord* pRecord;
};

// 0x00000001415AB910
int sub_00000001415AB910(ExceptionPointers* pPointers)
{
    return pPointers->pRecord->nCode == 0xE06D7363;
}
