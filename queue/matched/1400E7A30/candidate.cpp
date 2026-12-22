struct sub_00000001400E7A30_Info
{
    char pad00[0xEA];
    unsigned char nStage;                   // 0xEA
};

struct sub_00000001400E7A30_Object
{
    char pad00[0x0C];
    int nMode;                              // 0x0C
    sub_00000001400E7A30_Info** ppInfo;     // 0x10
    char pad18[0x5C - 0x18];
    int nTicks;                             // 0x5C
};

void sub_00000001400E2A20(sub_00000001400E7A30_Object* pObject);   // 0x00000001400E2A20
void sub_000000014027F030(sub_00000001400E7A30_Object* pObject);   // 0x000000014027F030
struct Registry_14028B4C0;
Registry_14028B4C0* Events();   // 0x000000014028B4C0
void Notify(char* pTarget, const void* pEvent);   // 0x00000001400780C0

// Moves the object from mode 1 to mode 2 once its tick count reaches the stage's (256 ticks per stage) and
// hands it to the list at 0x148 of 0x14028B4C0's record. Always reports success.
// 0x00000001400E7A30
bool sub_00000001400E7A30(sub_00000001400E7A30_Object* pObject)
{
    if (pObject->nMode == 1 && pObject->nTicks == (*pObject->ppInfo)->nStage << 8)
    {
        pObject->nMode = 2;
        pObject->nTicks = 0;
        sub_00000001400E2A20(pObject);
        sub_000000014027F030(pObject);
        char* pList = ((char*)Events()) + 0x148;
        sub_00000001400E7A30_Object* pEntry = pObject;
        Notify(pList, (const void*)((const bool*)&pEntry));   // the registry types the value as bool; here it is the object pointer
    }
    return true;
}
