extern "C" char _InterlockedExchange8(volatile char* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

void sub_00000001410F41A0(void* pObject);   // 0x00000001410F41A0
// iblis: differs this caller passes only rcx before its tail call
struct Object_1410F9FE0;
void sub_00000001410F9FE0(Object_1410F9FE0* pThis);   // 0x00000001410F9FE0
void sub_0000000141139860(void* pObject);   // 0x0000000141139860

struct sub_00000001410FA300_Object
{
    unsigned char aUnknown00[0x28];
    unsigned char aPart28[0x18];
    void* pPart40;
    void* pPart48;
    volatile char bBusy;
    unsigned char aPad51[3];
    int nState;
};

// 0x00000001410FA300
void sub_00000001410FA300(sub_00000001410FA300_Object* pObject)
{
    sub_00000001410F9FE0((Object_1410F9FE0*)pObject->pPart48);
    sub_0000000141139860(pObject->pPart40);
    _InterlockedExchange8(&pObject->bBusy, 0);
    pObject->nState = 0;
    sub_00000001410F41A0(pObject->aPart28);
}
