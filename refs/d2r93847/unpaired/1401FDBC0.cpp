// Whether the record 0x1400D96A0 finds for the argument has a class flag (+0xAF) in the mask 0x141D996DC. Written from the
// disassembly.

struct sub_00000001401FDBC0_Record
{
    char _unk0x00[0xAF];
    unsigned char nClassFlags;                       // +0xAF
};

char* sub_00000001400D96A0(void* pArg1, void* pArg2, void* pArg3);   // 0x00000001400D96A0
extern const unsigned int gLesserUndeadClassMask;   // 0x0000000141D996DC

// 0x00000001401FDBC0
bool sub_00000001401FDBC0(void* pArg)
{
    const sub_00000001401FDBC0_Record* pRecord = reinterpret_cast<const sub_00000001401FDBC0_Record*>(sub_00000001400D96A0(pArg, nullptr, nullptr));
    if (pRecord)
    {
        return (pRecord->nClassFlags & gLesserUndeadClassMask) != 0;
    }

    return false;
}
