extern int g_0000000141F64F2C;   // 0x0000000141F64F2C

struct Vector3_140FA6A80
{
    Vector3_140FA6A80() {}

    float fX;
    float fY;
    float fZ;
};

Vector3_140FA6A80 sub_0000000140F08D70(int nUnused, int nIndex, void* pSource, bool bFlag);   // 0x0000000140F08D70

struct Child_140FA6A80
{
    char pad00[0x10];               // 0x00
    int nState;                     // 0x10
    char pad14[0x60 - 0x14];        // 0x14
    Vector3_140FA6A80 tPosition;    // 0x60
};

struct Object_140FA6A80
{
    char pad000[0x1f0];             // 0x000
    char aSource[0x48];             // 0x1F0
    Child_140FA6A80* pChild;        // 0x238
};

void sub_0000000140FA7D20(Object_140FA6A80* pObject);   // 0x0000000140FA7D20

// 0x0000000140FA6A80
// When the child is in state 6, recomputes its position from the object's source data and refreshes the object.
bool sub_0000000140FA6A80(Object_140FA6A80* pObject)
{
    Child_140FA6A80* pChild = pObject->pChild;
    if (pChild && pChild->nState == 6)
    {
        Vector3_140FA6A80 tPosition = sub_0000000140F08D70(0, g_0000000141F64F2C, pObject->aSource, true);
        pChild->tPosition = tPosition;
        sub_0000000140FA7D20(pObject);
    }
    return true;
}
