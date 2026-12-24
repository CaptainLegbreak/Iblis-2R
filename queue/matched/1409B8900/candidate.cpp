struct D2Record140A2B510Strc
{
    unsigned char pad0x00[0x8];         // 0x00
    void* nField;                       // 0x08
};

// Returns a field of its record argument.
// 0x00000001409B8900
void* sub_00000001409B8900(void* pUnused0, D2Record140A2B510Strc* pRecord)
{
    return pRecord->nField;
}
