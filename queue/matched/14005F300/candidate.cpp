struct D2Record14005F300Strc
{
    void* pUnknown;                     // 0x00
    void* pField;                       // 0x08
};

// Returns the address of the record's second member.
// 0x000000014005F300
void** sub_000000014005F300(D2Record14005F300Strc* pRecord)
{
    return &pRecord->pField;
}
