struct D2CallbackStrc
{
    void* pUnknown;                         // 0x00
    void (*pfnCallback)(D2CallbackStrc*);   // 0x08
};

// Calls the callback stored in the record, passing the record.
// 0x0000000140066F80
void sub_0000000140066F80(D2CallbackStrc* pRecord)
{
    pRecord->pfnCallback(pRecord);
}
