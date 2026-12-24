struct sub_00000001400D03A0_Info
{
    char pad00[0xEA];
    unsigned char nStage;                   // 0xEA
};

struct sub_00000001400D03A0_Object
{
    char pad00[0x0C];
    int nMode;                              // 0x0C
    sub_00000001400D03A0_Info** ppInfo;     // 0x10
    char pad18[0x5C - 0x18];
    int nTicks;                             // 0x5C
};

void sub_00000001400CB3B0(sub_00000001400D03A0_Object* pObject);   // 0x00000001400CB3B0
void sub_0000000140238090(sub_00000001400D03A0_Object* pObject);   // 0x0000000140238090
struct Registry_140244490;
Registry_140244490* Events();   // 0x0000000140244490
void Notify(char* pTarget, const void* pEvent);   // 0x000000014006E4A0

// Moves the object from mode 1 to mode 2 once its tick count reaches the stage's (256 ticks per stage) and
// hands it to the list at 0x148 of 0x140244490's record. Always reports success.
// 0x00000001400D03A0
bool sub_00000001400D03A0(sub_00000001400D03A0_Object* pObject)
{
    if (pObject->nMode == 1 && pObject->nTicks == (*pObject->ppInfo)->nStage << 8)
    {
        pObject->nMode = 2;
        pObject->nTicks = 0;
        sub_00000001400CB3B0(pObject);
        sub_0000000140238090(pObject);
        char* pList = ((char*)Events()) + 0x148;
        sub_00000001400D03A0_Object* pEntry = pObject;
        Notify(pList, (const void*)((const bool*)&pEntry));   // the registry types the value as bool; here it is the object pointer
    }
    return true;
}
