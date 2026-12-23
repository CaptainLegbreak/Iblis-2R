extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct Allocator_14026DD00 { virtual void Slot0(); virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment); };
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Data_14026DD00 { char aUnk00[0xC]; int nId; char aUnk10[0x54-0x10]; unsigned char bFlag54; unsigned char bFlag55; char aUnk56[0xD8-0x56]; };
struct Object_14026DD00 { int nType; char aUnk04[0xC]; Data_14026DD00* pData; };
// 0x000000014026DD00
void sub_000000014026DD00(Object_14026DD00* pObject)
{
    if (!pObject)
        return;
    if (pObject->nType != 4)
        return;
    sub_00000001407D0100();
    Data_14026DD00* pData = (Data_14026DD00*)((Allocator_14026DD00*)((char*)&allocator))->Alloc(sizeof(Data_14026DD00), 16);
    memset(pData, 0, sizeof(Data_14026DD00));
    pData->nId = -1;
    pObject->pData = pData;
    if (pObject->nType == 4)
        pData->bFlag55 = 0xFF;
    if (pObject->nType == 4 && pObject->pData)
        pObject->pData->bFlag54 = 0;
}
