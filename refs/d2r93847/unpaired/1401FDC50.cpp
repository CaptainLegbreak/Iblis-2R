// Whether the record 0x1400D96A0 finds for the argument has a class flag (+0xAF) in the mask 0x141D996D0. Written from the
// disassembly.

struct sub_00000001401FDC50_Record
{
    char _unk0x00[0xAF];
    unsigned char nClassFlags;                       // +0xAF
};

char* sub_00000001400D96A0(void* pArg1, void* pArg2, void* pArg3);   // 0x00000001400D96A0
extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

// 0x00000001401FDC50
bool sub_00000001401FDC50(void* pArg)
{
    const sub_00000001401FDC50_Record* pRecord = reinterpret_cast<const sub_00000001401FDC50_Record*>(sub_00000001400D96A0(pArg, nullptr, nullptr));
    if (pRecord)
    {
        return (pRecord->nClassFlags & gdwBitMasks[0]) != 0;
    }

    return false;
}
