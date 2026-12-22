// 0x0000000140A34960  builds up to 32 {address, size, value} records on the stack (an address is the buffer's base
// plus its offset, the value is read through the second object) and hands them to the device's method at +0x160;
// with no records it passes null.

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct Resource_140A34960
{
    char pad00[0x10];
    unsigned long long nGpuAddress;         // 0x10
};

struct Counter_140A34960
{
    char pad00[0x08];
    unsigned int* pValue;                   // 0x08
};

struct Record_140A34960
{
    unsigned long long nAddress;            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nValue;                    // 0x0C
};

struct Device_140A34960
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Submit(void* pTarget, unsigned int nCount, const Record_140A34960* pRecords);   // +0x160
};

struct Context_140A34960
{
    char pad00[0x30];
    Device_140A34960* pDevice;              // 0x30

    void sub_0000000140A34960(void* pTarget, unsigned int nCount, Counter_140A34960** ppCounters,
        Resource_140A34960** ppResources, unsigned int* pOffsets, unsigned int* pSizes);
};

// 0x0000000140A34960
void Context_140A34960::sub_0000000140A34960(void* pTarget, unsigned int nCount, Counter_140A34960** ppCounters,
    Resource_140A34960** ppResources, unsigned int* pOffsets, unsigned int* pSizes)
{
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (nCount) { _ReadWriteBarrier(); }

    Record_140A34960 aRecords[32];
    Record_140A34960* pRecord = aRecords;
    for (unsigned int i = 0; i < nCount; ++i, ++pRecord)
    {
        pRecord->nAddress = ppResources[i]->nGpuAddress + pOffsets[i];
        pRecord->nSize = pSizes[i];
        pRecord->nValue = *ppCounters[i]->pValue;
    }
    pDevice->Submit(pTarget, nCount, nCount ? aRecords : 0);
}
