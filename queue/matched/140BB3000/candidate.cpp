struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern const char g_0000000141645A60[];   // 0x0000000141645A60
struct sub_0000000140BB3000_Entry { char a[0x128]; };
void sub_0000000140B903A0(sub_0000000140BB3000_Entry* pBegin, sub_0000000140BB3000_Entry* pEnd);   // 0x0000000140B903A0

struct sub_0000000140BB3000_Obj
{
    void* pVTable;
    char pad8[0x28];
    sub_0000000140BB3000_Entry* pEntries;
    unsigned long long nCount;
    long long nCapacity;
};

// 0x0000000140BB3000
void sub_0000000140BB3000(sub_0000000140BB3000_Obj* pThis)
{
    sub_0000000140B903A0(pThis->pEntries, pThis->pEntries + pThis->nCount);
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pEntries;
        sub_0000000140B3AC60()->Free(pData);
        pThis->pEntries = 0;
    }
    pThis->pVTable = (char*)g_0000000141645A60;
}
