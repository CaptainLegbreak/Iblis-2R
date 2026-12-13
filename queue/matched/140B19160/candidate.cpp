struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
    virtual void* Slot5(void* pValue);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// 0x0000000140B19160
void* sub_0000000140B19160(void* pUnused, void* pValue)
{
    if (pValue)
    {
        return sub_0000000140BB4BD0()->Slot5(pValue);
    }
    return nullptr;
}
