// True when the flag at +0x31C is clear and 0x140EDC290's value reaches the threshold byte at +0x318. Written
// from the disassembly.

struct sub_0000000140823D40_Object
{
    char _unk0x000[0x318];
    char nThreshold;                                 // +0x318
    char _unk0x319[0x3];
    int nFlag;                                       // +0x31C
};

char sub_0000000140EDC290();   // 0x0000000140EDC290

// 0x0000000140823D40
bool sub_0000000140823D40(sub_0000000140823D40_Object* pObject)
{
    return pObject->nFlag == 0 && sub_0000000140EDC290() >= pObject->nThreshold;
}
