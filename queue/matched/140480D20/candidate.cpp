struct Stack_140480CB0
{
    char unk0x00[0x18];
    char* pCur;                             // 0x18
    char* pEnd;                             // 0x20
};

struct Value_140480D20
{
    long long nValue;                       // 0x00
    char unk0x08[6];
    unsigned short nFlags;                  // 0x0E
};

struct Writer_140480D20
{
    char unk0x00[0x20];
    Stack_140480CB0 arena;                  // 0x20
};

void sub_00000001404810C0(Stack_140480CB0* pStack);   // 0x00000001404810C0

// Pushes a 16-byte integer value from the arena (signed or unsigned flags by sign) and returns true.
// 0x0000000140480D20
bool sub_0000000140480D20(Writer_140480D20* pThis, int nValue)
{
    Stack_140480CB0* pArena = &pThis->arena;
    if (pArena->pEnd - pArena->pCur < (long long)sizeof(Value_140480D20))
        sub_00000001404810C0(pArena);
    Value_140480D20* pNew = reinterpret_cast<Value_140480D20*>(pArena->pCur);
    pArena->pCur += sizeof(Value_140480D20);
    *pNew = Value_140480D20();
    pNew->nFlags = nValue >= 0 ? 0x1F6 : 0xB6;
    pNew->nValue = nValue;
    return true;
}
