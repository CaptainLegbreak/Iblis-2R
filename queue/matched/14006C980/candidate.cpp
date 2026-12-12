struct D2CallbackStrc
{
    void* pUnknown;                         // 0x00
    void (*pfnCallback)(D2CallbackStrc*);   // 0x08
};

// Calls the callback stored in the record, passing the record.
// 0x000000014006C980
void sub_000000014006C980(D2CallbackStrc* pRecord)
{
    pRecord->pfnCallback(pRecord);
}
