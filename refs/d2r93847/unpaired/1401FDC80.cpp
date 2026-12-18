// Whether the record 0x1400D96A0 finds for the argument has a class flag (+0xAF) in the mask 0x141D996E0. Written from the
// disassembly.

struct sub_00000001401FDC80_Record
{
    char _unk0x00[0xAF];
    unsigned char nClassFlags;                       // +0xAF
};

char* sub_00000001400D96A0(void* pArg1, void* pArg2, void* pArg3);   // 0x00000001400D96A0
extern const unsigned char gGreaterUndeadClassMask;   // 0x0000000141D996E0

// 0x00000001401FDC80
bool sub_00000001401FDC80(void* pArg)
{
    const sub_00000001401FDC80_Record* pRecord = reinterpret_cast<const sub_00000001401FDC80_Record*>(sub_00000001400D96A0(pArg, nullptr, nullptr));
    if (pRecord)
    {
        return (pRecord->nClassFlags & gGreaterUndeadClassMask) != 0;
    }

    return false;
}
