typedef unsigned char uint8_t;

struct Owner_1400DB790
{
    unsigned char pad00[0x1BD];
    uint8_t nVersion;                    // 0x1BD
};

struct Record_1400DB790
{
    unsigned char pad00[0x34];
    unsigned char nMode;                 // 0x34
};

struct Object_1400DB790
{
    unsigned int nFlags;                 // 0x00
    unsigned char pad04[0x08 - 0x04];
    Owner_1400DB790* pOwner;             // 0x08
    unsigned char pad10[0x28 - 0x10];
    short** ppValue;                     // 0x28
};

struct Resource_1400F39F0;
struct Record_1401B7560;
int sub_00000001400DB6B0(Resource_1400F39F0* pObject);   // 0x00000001400DB6B0
int sub_000000014006C480(void* pOwner);   // 0x000000014006C480
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nValue);   // 0x0000000140067390
void sub_00000001400DB0E0(Resource_1400F39F0* pObject);   // 0x00000001400DB0E0

// 0x00000001400DB790
int sub_00000001400DB790(Object_1400DB790* pObject, short** ppValue)
{
    if (sub_00000001400DB6B0((Resource_1400F39F0*)pObject))
    {
        pObject->ppValue = ppValue;
        if (sub_000000014006C480(pObject->pOwner))
        {
            Record_1400DB790* pRecord = (Record_1400DB790*)sub_0000000140067390(!pObject->pOwner ? (uint8_t)0 : pObject->pOwner->nVersion, !pObject->ppValue ? 0 : **pObject->ppValue);
            if (pRecord->nMode == 1 && !(pObject->nFlags & 0x40))
                pObject->nFlags |= 0x80;
            sub_00000001400DB0E0((Resource_1400F39F0*)pObject);
        }
    }
    return 1;
}
