// Returns an object's id; for a remapped object (flag 8) the id is first translated through the lookup, passing its
// type and the coordinate that applies to it (the path's coordinate for a player or monster with a path).
struct Object_1400DD6C0
{
    unsigned int nType;         // 0x00
    unsigned int nId;           // 0x04
    char pad08[0x4];
    int nCoord;                 // 0x0C
    char pad10[0x40 - 0x10];
    void* pPath;                // 0x40
    char pad48[0x58 - 0x48];
    int nPathCoord;             // 0x58
    char pad5C[0x128 - 0x5C];
    unsigned char nFlags;       // 0x128
};

struct Point_1400DD6C0 { int nX; int nY; };

void sub_0000000140293F90(Object_1400DD6C0* pObject, unsigned int* pType, unsigned int* pId, Point_1400DD6C0* pCoord);   // 0x0000000140293F90

// 0x00000001400DD6C0
unsigned int sub_00000001400DD6C0(Object_1400DD6C0* pObject)
{
    if (pObject)
    {
        if (!(pObject->nFlags & 8))
            return pObject->nId;
        unsigned int nType = pObject->nType;
        unsigned int nId = pObject->nId;
        Point_1400DD6C0 tCoord;
        if (nType <= 1 && pObject->pPath)
            tCoord.nX = pObject->nPathCoord;
        else
            tCoord.nX = pObject->nCoord;
        sub_0000000140293F90(pObject, &nType, &nId, &tCoord);
        return nId;
    }
    return 0xFFFFFFFF;
}
