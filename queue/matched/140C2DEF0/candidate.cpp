struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern const char g_00000001417320E0[];   // 0x00000001417320E0
struct sub_0000000140C2DEF0_Entry { char a[0x128]; };
void sub_0000000140C0B070(sub_0000000140C2DEF0_Entry* pBegin, sub_0000000140C2DEF0_Entry* pEnd);   // 0x0000000140C0B070

struct sub_0000000140C2DEF0_Obj
{
    void* pVTable;
    char pad8[0x28];
    sub_0000000140C2DEF0_Entry* pEntries;
    unsigned long long nCount;
    long long nCapacity;
};

// 0x0000000140C2DEF0
void sub_0000000140C2DEF0(sub_0000000140C2DEF0_Obj* pThis)
{
    sub_0000000140C0B070(pThis->pEntries, pThis->pEntries + pThis->nCount);
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pEntries;
        sub_0000000140BB4BD0()->Free(pData);
        pThis->pEntries = 0;
    }
    pThis->pVTable = (char*)g_00000001417320E0;
}
