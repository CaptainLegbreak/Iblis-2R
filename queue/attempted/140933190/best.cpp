struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_00000001409B4C60(void* pObject);   // 0x00000001409B4C60
extern const char g_00000001417615F8[];   // 0x00000001417615F8
struct Object_140933190 { char aUnk00[0x28]; const void* pVtable; char aUnk30[0x178-0x30]; void* pData; long long nSize; long long nCapacity; };
// 0x0000000140933190
void sub_0000000140933190(void* pUnused, Object_140933190* pObject)
{
    pObject->pVtable = g_00000001417615F8;
    pObject->nSize = 0;
    if (pObject->nCapacity >= 0)
    {
        void* pData = pObject->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pObject->pData = 0;
    }
    sub_00000001409B4C60(&pObject->pVtable);
    sub_0000000140BB4BD0()->Free(pObject);
}
