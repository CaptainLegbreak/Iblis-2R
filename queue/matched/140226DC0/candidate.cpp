extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct Allocator_140226DC0 { virtual void Slot0(); virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment); };
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct Data_140226DC0 { char aUnk00[0xC]; int nId; char aUnk10[0x54-0x10]; unsigned char bFlag54; unsigned char bFlag55; char aUnk56[0xD8-0x56]; };
struct Object_140226DC0 { int nType; char aUnk04[0xC]; Data_140226DC0* pData; };
// 0x0000000140226DC0
void sub_0000000140226DC0(Object_140226DC0* pObject)
{
    if (!pObject)
        return;
    if (pObject->nType != 4)
        return;
    sub_000000014075F1C0();
    Data_140226DC0* pData = (Data_140226DC0*)((Allocator_140226DC0*)((char*)&allocator))->Alloc(sizeof(Data_140226DC0), 16);
    memset(pData, 0, sizeof(Data_140226DC0));
    pData->nId = -1;
    pObject->pData = pData;
    if (pObject->nType == 4)
        pData->bFlag55 = 0xFF;
    if (pObject->nType == 4 && pObject->pData)
        pObject->pData->bFlag54 = 0;
}
