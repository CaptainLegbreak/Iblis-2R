typedef unsigned char uint8_t;

struct Owner_1400F34E0
{
    unsigned char pad00[0x1BD];
    uint8_t nVersion;                    // 0x1BD
};

struct Record_1400F34E0
{
    unsigned char pad00[0x34];
    unsigned char nMode;                 // 0x34
};

struct Object_1400F34E0
{
    unsigned int nFlags;                 // 0x00
    unsigned char pad04[0x08 - 0x04];
    Owner_1400F34E0* pOwner;             // 0x08
    unsigned char pad10[0x28 - 0x10];
    short** ppValue;                     // 0x28
};

struct Resource_1400F39F0;
struct Record_1401B7560;
int sub_00000001400F3400(Resource_1400F39F0* pObject);   // 0x00000001400F3400
int sub_0000000140075F80(void* pOwner);   // 0x0000000140075F80
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nValue);   // 0x000000014006CD90
void sub_00000001400F2E50(Resource_1400F39F0* pObject);   // 0x00000001400F2E50

// 0x00000001400F34E0
int sub_00000001400F34E0(Object_1400F34E0* pObject, short** ppValue)
{
    if (sub_00000001400F3400((Resource_1400F39F0*)pObject))
    {
        pObject->ppValue = ppValue;
        if (sub_0000000140075F80(pObject->pOwner))
        {
            Record_1400F34E0* pRecord = (Record_1400F34E0*)sub_000000014006CD90(!pObject->pOwner ? (uint8_t)0 : pObject->pOwner->nVersion, !pObject->ppValue ? 0 : **pObject->ppValue);
            if (pRecord->nMode == 1 && !(pObject->nFlags & 0x40))
                pObject->nFlags |= 0x80;
            sub_00000001400F2E50((Resource_1400F39F0*)pObject);
        }
    }
    return 1;
}
