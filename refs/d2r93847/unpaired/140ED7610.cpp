// Member returning a 32-byte value by copy from the +0x08 object's slot 12 (called with the argument). Written
// from the disassembly.

struct sub_0000000140ED7610_Value
{
    float aValues[8];
};

struct sub_0000000140ED7610_Source;

struct sub_0000000140ED7610_SourceVTable
{
    void* aUnknown[12];
    const sub_0000000140ED7610_Value* (*pfGet)(sub_0000000140ED7610_Source* pThis, void* pArg);   // +0x60
};

struct sub_0000000140ED7610_Source
{
    const sub_0000000140ED7610_SourceVTable* pVTable;
};

struct sub_0000000140ED7610_Self
{
    void* pVtable;                                   // +0x00
    sub_0000000140ED7610_Source* pSource;            // +0x08

    sub_0000000140ED7610_Value sub_0000000140ED7610(void* pArg);
};

// 0x0000000140ED7610
sub_0000000140ED7610_Value sub_0000000140ED7610_Self::sub_0000000140ED7610(void* pArg)
{
    return *pSource->pVTable->pfGet(pSource, pArg);
}
