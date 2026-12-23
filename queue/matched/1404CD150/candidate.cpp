struct Stack_1404CD0E0
{
    char unk0x00[0x18];
    char* pCur;                             // 0x18
    char* pEnd;                             // 0x20
};

struct Value_1404CD150
{
    long long nValue;                       // 0x00
    char unk0x08[6];
    unsigned short nFlags;                  // 0x0E
};

struct Writer_1404CD150
{
    char unk0x00[0x20];
    Stack_1404CD0E0 arena;                  // 0x20
};

void sub_00000001404CD4F0(Stack_1404CD0E0* pStack);   // 0x00000001404CD4F0

// Pushes a 16-byte integer value from the arena (signed or unsigned flags by sign) and returns true.
// 0x00000001404CD150
bool sub_00000001404CD150(Writer_1404CD150* pThis, int nValue)
{
    Stack_1404CD0E0* pArena = &pThis->arena;
    if (pArena->pEnd - pArena->pCur < (long long)sizeof(Value_1404CD150))
        sub_00000001404CD4F0(pArena);
    Value_1404CD150* pNew = reinterpret_cast<Value_1404CD150*>(pArena->pCur);
    pArena->pCur += sizeof(Value_1404CD150);
    *pNew = Value_1404CD150();
    pNew->nFlags = nValue >= 0 ? 0x1F6 : 0xB6;
    pNew->nValue = nValue;
    return true;
}
