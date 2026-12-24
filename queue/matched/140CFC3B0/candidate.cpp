struct Vector_140D15C50
{
    float x;
    float y;
    float z;
};

struct Channel_140D15C50
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30();
    virtual int Update3D();                     // 0xF8

    char pad08[0x48 - 0x08];
    unsigned int nFlags;                        // 0x48
};

struct Sound3D_140D15C50
{
    char pad000[0x88];
    int nChannels;                              // 0x88
    Channel_140D15C50* apChannels[1];           // 0x90
    char pad098[0x114 - 0x98];
    unsigned int nFlags;                        // 0x114
    char pad118[0x214 - 0x118];
    Vector_140D15C50 tPosition;                 // 0x214
    Vector_140D15C50 tVelocity;                 // 0x220

    int Set3DAttributes(const Vector_140D15C50* pPosition, const Vector_140D15C50* pVelocity);   // 0x0000000140D15C50
};


struct Entry_140CFC3B0
{
    char pad0x000[0x110];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x18C];
};

struct System_140CFC3B0
{
    char pad0x0000[0x08];
    System_140CFC3B0* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFC3B0* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFC3B0* NextSystem_140CFC3B0(System_140CFC3B0* pSystem)
{
    System_140CFC3B0* pLink = pSystem->pNext;
    return pLink ? (System_140CFC3B0*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFC3B0(unsigned long long nHandle64, Entry_140CFC3B0** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFC3B0* pHead = (System_140CFC3B0*)g_00000001418A95B8->pFirst;
        for (System_140CFC3B0* pSystem = NextSystem_140CFC3B0(pHead); pSystem != pHead; pSystem = NextSystem_140CFC3B0(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFC3B0* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFC3B0* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

// Resolves the 3D sound's handle and sets its position and velocity; returns the error code when the handle is
// stale or unknown.
// 0x0000000140CFC3B0
int sub_0000000140CFC3B0(unsigned long long nHandle, const Vector_140D15C50* pPosition, const Vector_140D15C50* pVelocity)
{
    Entry_140CFC3B0* pEntry;
    int nError = FindEntry_140CFC3B0(nHandle, &pEntry);
    if (nError != 0)
        return nError;
    return ((Sound3D_140D15C50*)pEntry)->Set3DAttributes(pPosition, pVelocity);
}
