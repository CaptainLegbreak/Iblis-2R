struct D2GlobalStateStrc
{
    char pad0x0000[0x129090];
    unsigned char nDifficultyMode;          // 0x1290A0
};

D2GlobalStateStrc* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs returns the global state whose difficulty mode is read here

struct Object_1405D5060
{
    char aUnk000[0x318];
    char nRequired;                         // 0x318
    char aUnk319[0x31C - 0x319];
    int nLocked;                            // 0x31C
};

inline char GetLevel()
{
    switch (sub_00000001407EA880()->nDifficultyMode)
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

// 0x00000001405D5060
bool sub_00000001405D5060(Object_1405D5060* pThis)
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
