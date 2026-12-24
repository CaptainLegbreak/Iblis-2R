struct Real_140CFCDB0
{
    // 0x48: capability flags (0x10: has a low-pass gain), 0x4C: mode flags (0x20: needs the DSP update)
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
    virtual int IsPlaying(bool* pPlaying);  // +0x78
};

struct Entry_140CFCDB0
{
    char pad0x000[0x90];
    Real_140CFCDB0* pReal;          // 0x90
    char pad0x098[0x78];
    unsigned int nHandle;           // 0x110
    unsigned int dwFlags;           // 0x114
    char pad0x118[0x288 - 0x118];
    float fLowPassGain;             // 0x288
    char pad0x28C[0x2A0 - 0x28C];
};

struct System_140CFCDB0
{
    char pad0x0000[0x08];
    System_140CFCDB0* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFCDB0* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFCDB0* NextSystem_140CFCDB0(System_140CFCDB0* pSystem)
{
    System_140CFCDB0* pLink = pSystem->pNext;
    return pLink ? (System_140CFCDB0*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFCDB0(unsigned long long nHandle64, Entry_140CFCDB0** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFCDB0* pHead = (System_140CFCDB0*)g_00000001418A95B8->pFirst;
        for (System_140CFCDB0* pSystem = NextSystem_140CFCDB0(pHead); pSystem != pHead; pSystem = NextSystem_140CFCDB0(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFCDB0* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFCDB0* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

struct RealFlags_140CFCDB0
{
    char pad0x00[0x48];
    unsigned int dwCaps;            // 0x48
    unsigned int dwMode;            // 0x4C
};

int sub_0000000140D142D0(Entry_140CFCDB0* pEntry, void* p1, void* p2);   // 0x0000000140D142D0
// iblis: differs middleware (FMOD) DSP update; called here with two null arguments

static inline int SetLowPassGain_140CFCDB0(Entry_140CFCDB0* pEntry, float fGain)
{
    RealFlags_140CFCDB0* pReal = (RealFlags_140CFCDB0*)pEntry->pReal;
    if (!pReal)
        return 0x24;
    if (!(pReal->dwCaps & 0x10))
        return 0x2F;
    if (fGain < 0.0f || fGain > 1.0f)
        return 0x25;
    pEntry->fLowPassGain = fGain;
    if ((pReal->dwMode & 0x20) && fGain < 1.0f)
        return sub_0000000140D142D0(pEntry, nullptr, nullptr);
    return 0;
}

// Sets the low-pass gain (0 to 1) of the channel behind a handle (FMOD-style result codes: 0x24 bad handle,
// 0x25 bad parameter, 0x2F unsupported).
// 0x0000000140CFCDB0
int sub_0000000140CFCDB0(unsigned long long nHandle, float fGain)
{
    Entry_140CFCDB0* pEntry;
    int nResult = FindEntry_140CFCDB0(nHandle, &pEntry);
    if (nResult != 0)
        return nResult;
    return SetLowPassGain_140CFCDB0(pEntry, fGain);
}
