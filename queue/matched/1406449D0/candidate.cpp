struct D2GlobalStateStrc
{
    char pad0x0000[0x1290A0];
    unsigned char nDifficultyMode;          // 0x1290A0
};

D2GlobalStateStrc* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs returns the global state whose difficulty mode is read here

struct Object_1406449D0
{
    char aUnk000[0x318];
    char nRequired;                         // 0x318
    char aUnk319[0x31C - 0x319];
    int nLocked;                            // 0x31C
};

inline char GetLevel()
{
    switch (sub_000000014085BA30()->nDifficultyMode)
    {
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    case 4:
        return 3;
    default:
        return 0;
    }
}

// 0x00000001406449D0
bool sub_00000001406449D0(Object_1406449D0* pThis)
{
    if (pThis->nLocked != 0)
    {
        return false;
    }
    if (GetLevel() < pThis->nRequired)
    {
        return false;
    }
    return true;
}
