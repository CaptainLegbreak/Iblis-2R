extern int g_0000000141E75CBC;   // 0x0000000141E75CBC

struct Vector3_140F22750
{
    Vector3_140F22750() {}

    float fX;
    float fY;
    float fZ;
};

Vector3_140F22750 sub_0000000140E84A40(int nUnused, int nIndex, void* pSource, bool bFlag);   // 0x0000000140E84A40

struct Child_140F22750
{
    char pad00[0x10];               // 0x00
    int nState;                     // 0x10
    char pad14[0x60 - 0x14];        // 0x14
    Vector3_140F22750 tPosition;    // 0x60
};

struct Object_140F22750
{
    char pad000[0x1f0];             // 0x000
    char aSource[0x48];             // 0x1F0
    Child_140F22750* pChild;        // 0x238
};

void sub_0000000140F239F0(Object_140F22750* pObject);   // 0x0000000140F239F0

// 0x0000000140F22750
// When the child is in state 6, recomputes its position from the object's source data and refreshes the object.
bool sub_0000000140F22750(Object_140F22750* pObject)
{
    Child_140F22750* pChild = pObject->pChild;
    if (pChild && pChild->nState == 6)
    {
        Vector3_140F22750 tPosition = sub_0000000140E84A40(0, g_0000000141E75CBC, pObject->aSource, true);
        pChild->tPosition = tPosition;
        sub_0000000140F239F0(pObject);
    }
    return true;
}
