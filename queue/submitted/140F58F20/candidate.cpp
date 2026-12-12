// Returns 2 when the object's kind is flagged in the kind table (or is kind 36), else 0.

struct KindInfo
{
    int nFlag;
    unsigned char pad4[28];
};

extern const KindInfo g_000000014165B15C[];   // 0x000000014165B15C

struct Object
{
    unsigned char pad0[0x58];
    int nKind;
};

// 0x0000000140F58F20
int sub_0000000140F58F20(Object* pObject)
{
    int nKind = pObject->nKind;
    if (g_000000014165B15C[nKind].nFlag == 1 || nKind == 36)
    {
        return 2;
    }
    return 0;
}
