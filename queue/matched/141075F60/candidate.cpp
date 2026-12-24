extern "C" char _InterlockedExchange8(volatile char* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

void sub_000000014106FEC0(void* pObject);   // 0x000000014106FEC0
// iblis: differs this caller passes only rcx before its tail call
struct Object_141075C40;
void sub_0000000141075C40(Object_141075C40* pThis);   // 0x0000000141075C40
void sub_00000001410B5220(void* pObject);   // 0x00000001410B5220

struct sub_0000000141075F60_Object
{
    unsigned char aUnknown00[0x28];
    unsigned char aPart28[0x18];
    void* pPart40;
    void* pPart48;
    volatile char bBusy;
    unsigned char aPad51[3];
    int nState;
};

// 0x0000000141075F60
void sub_0000000141075F60(sub_0000000141075F60_Object* pObject)
{
    sub_0000000141075C40((Object_141075C40*)pObject->pPart48);
    sub_00000001410B5220(pObject->pPart40);
    _InterlockedExchange8(&pObject->bBusy, 0);
    pObject->nState = 0;
    sub_000000014106FEC0(pObject->aPart28);
}
