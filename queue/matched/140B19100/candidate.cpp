struct IAllocator_140B19100 { virtual void Slot0(); virtual void Slot1(); virtual void* Slot2(void* pA, void* pB, void* pC); };
IAllocator_140B19100* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs this caller needs the allocator's third slot with its three arguments, which the shared interface leaves as Slot2()
// 0x0000000140B19100
void* sub_0000000140B19100(void* pUnused, void* pA, void* pB, void* pC)
{
    return sub_0000000140BB4BD0()->Slot2(pA, pB, pC);
}
