struct Key_1400E1E00
{
    char aName[0x20];                       // 0x00
    unsigned short nId;                     // 0x20
};

#pragma pack(push, 1)
// The command bytes at the start of the key buffer.
struct Command_14009A650
{
    unsigned char nCommand;                 // 0x00
    unsigned char nAction;                  // 0x01
    unsigned char nArg;                     // 0x02
    unsigned int nValue;                    // 0x03
};
#pragma pack(pop)

struct UI
{
    unsigned char reserved[0xD9];
    bool bD9;       // 0xD9
};

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern int g_0000000141DEE974;   // 0x0000000141DEE974
void sub_00000001401163A0(Key_1400E1E00* pKey);   // 0x00000001401163A0

// Stores the new level (0 to 8) and, when the screen is up and the level changed, sends a raise or lower command.
// 0x000000014009A650
void sub_000000014009A650(void* pContext, const int* pLevel)
{
    int nLevel = *pLevel;
    int nOld = g_0000000141DEE974;
    g_0000000141DEE974 = (unsigned int)nLevel <= 8 ? nLevel : nOld;
    if (g_0000000141E076A8 && g_0000000141E076A8->bD9 && nOld != nLevel)
    {
        Key_1400E1E00 tKey = {};
        Command_14009A650* pCommand = reinterpret_cast<Command_14009A650*>(tKey.aName);
        pCommand->nCommand = 0x5A;
        pCommand->nAction = 0x16 + (nLevel < nOld);
        pCommand->nArg = 0;
        pCommand->nValue = 0;
        sub_00000001401163A0(&tKey);
    }
}
