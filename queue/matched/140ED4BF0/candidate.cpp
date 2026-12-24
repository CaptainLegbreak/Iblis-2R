// Returns 2 when the object's kind is flagged in the kind table (or is kind 36), else 0.

struct KindInfo
{
    int nFlag;
    unsigned char pad4[28];
};

extern const KindInfo g_00000001415793BC[];   // 0x00000001415793BC

struct Object
{
    unsigned char pad0[0x58];
    int nKind;
};

// 0x0000000140ED4BF0
int sub_0000000140ED4BF0(Object* pObject)
{
    int nKind = pObject->nKind;
    if (g_00000001415793BC[nKind].nFlag == 1 || nKind == 36)
    {
        return 2;
    }
    return 0;
}
