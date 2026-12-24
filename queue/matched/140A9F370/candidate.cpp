struct IAllocator_140A9F370 { virtual void Slot0(); virtual void Slot1(); virtual void* Slot2(void* pA, void* pB, void* pC); };
IAllocator_140A9F370* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs this caller needs the allocator's third slot with its three arguments, which the shared interface leaves as Slot2()
// 0x0000000140A9F370
void* sub_0000000140A9F370(void* pUnused, void* pA, void* pB, void* pC)
{
    return sub_0000000140B3AC60()->Slot2(pA, pB, pC);
}
