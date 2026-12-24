struct ExceptionRecord
{
    unsigned int nCode;
};

struct ExceptionPointers
{
    ExceptionRecord* pRecord;
};

// 0x000000014151D220
int sub_000000014151D220(ExceptionPointers* pPointers)
{
    return pPointers->pRecord->nCode == 0xE06D7363;
}
