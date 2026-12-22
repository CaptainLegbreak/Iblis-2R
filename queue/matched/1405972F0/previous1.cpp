struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140085E30(char* pThis);   // 0x0000000140085E30
// iblis: differs this caller passes only the object
struct Entry1405972F0
{
    char* pData;
    char _unk0x08[0x8];
    long long nCapacity;
    char _unk0x18[0xA0];
    char Tail[0x20];
};

// Destroys every entry in [pFirst, pLast).
// 0x00000001405972F0
void sub_00000001405972F0(Entry1405972F0* pFirst, Entry1405972F0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        sub_0000000140085E30(pFirst->Tail);
        if (pFirst->nCapacity >= 0)
        {
            char* pData = pFirst->pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
}
