#include <atomic>
// 0x140CFD040's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140CFD040 {
struct Entry_140CFD040
{
    char pad0x000[0x110];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x18C];
};

struct System_140CFD040
{
    char pad0x0000[0x08];
    System_140CFD040* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFD040* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFD040* NextSystem_140CFD040(System_140CFD040* pSystem)
{
    System_140CFD040* pLink = pSystem->pNext;
    return pLink ? (System_140CFD040*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFD040(unsigned long long nHandle64, Entry_140CFD040** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFD040* pHead = (System_140CFD040*)g_00000001418A95B8->pFirst;
        for (System_140CFD040* pSystem = NextSystem_140CFD040(pHead); pSystem != pHead; pSystem = NextSystem_140CFD040(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFD040* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFD040* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

int sub_0000000140D161C0(Entry_140CFD040* pEntry, bool* pResult);   // 0x0000000140D161C0

// Resolve the sound handle before forwarding the request to the channel entry.
// 0x0000000140CFD040
static __declspec(noinline) int sub_0000000140CFD040(unsigned long long nHandle, bool* pResult)
{
    Entry_140CFD040* pEntry;
    int nError = FindEntry_140CFD040(nHandle, &pEntry);
    if (nError != 0)
    {
        if (pResult)
            *pResult = false;
        return nError;
    }
    return sub_0000000140D161C0(pEntry, pResult);
}
}

// 0x140CFBE70's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140CFBE70 {
struct Entry_140CFBE70
{
    char pad0x000[0x110];
    unsigned int nHandle;           // 0x110
    char pad0x114[8];
    unsigned int nValue;            // 0x11C
    char pad0x120[0x180];
};

struct System_140CFBE70
{
    char pad0x0000[0x08];
    System_140CFBE70* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFBE70* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFBE70* NextSystem_140CFBE70(System_140CFBE70* pSystem)
{
    System_140CFBE70* pLink = pSystem->pNext;
    return pLink ? (System_140CFBE70*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFBE70(unsigned long long nHandle64, Entry_140CFBE70** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFBE70* pHead = (System_140CFBE70*)g_00000001418A95B8->pFirst;
        for (System_140CFBE70* pSystem = NextSystem_140CFBE70(pHead); pSystem != pHead; pSystem = NextSystem_140CFBE70(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFBE70* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFBE70* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

int sub_0000000140D120C0(Entry_140CFBE70* pEntry);   // 0x0000000140D120C0

// Resolve the sound handle before forwarding the request to the channel entry.
// 0x0000000140CFBE70
static __declspec(noinline) int sub_0000000140CFBE70(unsigned long long nHandle, unsigned int nValue)
{
    Entry_140CFBE70* pEntry;
    int nError = FindEntry_140CFBE70(nHandle, &pEntry);
    if (nError != 0)
        return nError;
    if (nValue <= 0x100)
    {
        pEntry->nValue = nValue;
        return sub_0000000140D120C0(pEntry);
    }
    return 0x25;
}
}

// 0x140CFD440's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140CFD440 {
struct Entry_140CFD440
{
    char pad0x000[0x110];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x18C];
};

struct System_140CFD440
{
    char pad0x0000[0x08];
    System_140CFD440* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFD440* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFD440* NextSystem_140CFD440(System_140CFD440* pSystem)
{
    System_140CFD440* pLink = pSystem->pNext;
    return pLink ? (System_140CFD440*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFD440(unsigned long long nHandle64, Entry_140CFD440** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    unsigned int nSerial = nHandle & 0xFFFF;
    if (nSerial != 0)
    {
        System_140CFD440* pHead = (System_140CFD440*)g_00000001418A95B8->pFirst;
        for (System_140CFD440* pSystem = NextSystem_140CFD440(pHead); pSystem != pHead; pSystem = NextSystem_140CFD440(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFD440* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFD440* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

// Sets a sound's loop points; each unit is a time unit id.
int sub_0000000140D17060(Entry_140CFD440* pEntry, unsigned int nValue, int nValueUnit, unsigned int nOther, int nOtherUnit);   // 0x0000000140D17060

// Resolve the sound handle before setting its loop points.
// 0x0000000140CFD440
static __declspec(noinline) int sub_0000000140CFD440(unsigned long long nHandle, unsigned int nStart, int nStartUnit, unsigned int nEnd, int nEndUnit)
{
    Entry_140CFD440* pEntry;
    int nError = FindEntry_140CFD440(nHandle, &pEntry);
    if (nError != 0)
        return nError;
    return sub_0000000140D17060(pEntry, nStart, nStartUnit, nEnd, nEndUnit);
}
}

// 0x140CFC1C0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140CFC1C0 {
struct Entry_140CFC1C0
{
    char pad0x000[0x110];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x18C];
};

struct System_140CFC1C0
{
    char pad0x0000[0x08];
    System_140CFC1C0* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFC1C0* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFC1C0* NextSystem_140CFC1C0(System_140CFC1C0* pSystem)
{
    System_140CFC1C0* pLink = pSystem->pNext;
    return pLink ? (System_140CFC1C0*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFC1C0(unsigned long long nHandle64, Entry_140CFC1C0** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFC1C0* pHead = (System_140CFC1C0*)g_00000001418A95B8->pFirst;
        for (System_140CFC1C0* pSystem = NextSystem_140CFC1C0(pHead); pSystem != pHead; pSystem = NextSystem_140CFC1C0(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFC1C0* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFC1C0* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

int sub_0000000140D15EA0(Entry_140CFC1C0* pEntry, void* pData, bool bFirst, bool bSecond);   // 0x0000000140D15EA0

// Resolve the sound handle before forwarding the request to the channel entry.
// 0x0000000140CFC1C0
static __declspec(noinline) int sub_0000000140CFC1C0(unsigned long long nHandle, void* pData)
{
    Entry_140CFC1C0* pEntry;
    int nError = FindEntry_140CFC1C0(nHandle, &pEntry);
    if (nError != 0)
        return nError;
    return sub_0000000140D15EA0(pEntry, pData, true, false);
}
}

// 0x140CFC3B0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140CFC3B0 {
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
static __declspec(noinline) int sub_0000000140CFC3B0(unsigned long long nHandle, const Vector_140D15C50* pPosition, const Vector_140D15C50* pVelocity)
{
    Entry_140CFC3B0* pEntry;
    int nError = FindEntry_140CFC3B0(nHandle, &pEntry);
    if (nError != 0)
        return nError;
    return ((Sound3D_140D15C50*)pEntry)->Set3DAttributes(pPosition, pVelocity);
}
}

// 0x140CFC9C0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140CFC9C0 {
struct Key_140CFC9C0
{
    float fTime;
    float fValue;
    float fExtra;
};

struct Entry_140CFB240
{
    char pad0x000[0x110];
    unsigned int nHandle;           // 0x110
    unsigned int nFlags;            // 0x114
    char pad0x118[0x160];
    const Key_140CFC9C0* pKeys;     // 0x278
    int nKeys;                      // 0x280
    char pad0x284[0x1C];
};

struct System_140CFB240
{
    char pad0x0000[0x08];
    System_140CFB240* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFB240* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFB240* NextSystem_140CFB240(System_140CFB240* pSystem)
{
    System_140CFB240* pLink = pSystem->pNext;
    return pLink ? (System_140CFB240*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFB240(unsigned long long nHandle64, Entry_140CFB240** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = static_cast<unsigned short>(nHandle64);
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFB240* pHead = (System_140CFB240*)g_00000001418A95B8->pFirst;
        for (System_140CFB240* pSystem = NextSystem_140CFB240(pHead); pSystem != pHead; pSystem = NextSystem_140CFB240(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFB240* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFB240* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

static inline int SetKeys_140CFC9C0(Entry_140CFB240* pEntry, const Key_140CFC9C0* pKeys, int nKeys)
{
    long long nCount = nKeys;
    if (nKeys < 0)
        return 0x25;
    if (pKeys && (unsigned long long)nCount > 1)
    {
        long long i = 1;
        do
        {
            if (pKeys[i - 1].fTime >= pKeys[i].fTime)
                return 0x25;
            if (pKeys[i].fValue < 0.0f || pKeys[i].fValue > 1.0f)
                return 0x25;
        } while (++i < nCount);
    }
    pEntry->nFlags |= 0x10;
    pEntry->pKeys = pKeys;
    pEntry->nKeys = nKeys;
    return 0;
}

// Resolves the handle and sets its entry's key list; the keys need rising times and values in [0, 1].
// 0x0000000140CFC9C0
static __declspec(noinline) int sub_0000000140CFC9C0(unsigned long long nHandle, const Key_140CFC9C0* pKeys, int nKeys)
{
    Entry_140CFB240* pEntry;
    int nResult = FindEntry_140CFB240(nHandle, &pEntry);
    if (nResult != 0)
        return nResult;
    nResult = SetKeys_140CFC9C0(pEntry, pKeys, nKeys);
    return nResult;
}
}

// 0x140CFBB60's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140CFBB60 {
struct Entry_140CFBB60
{
    char pad0x000[0x110];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x18C];
};

struct System_140CFBB60
{
    char pad0x0000[0x08];
    System_140CFBB60* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFBB60* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFBB60* NextSystem_140CFBB60(System_140CFBB60* pSystem)
{
    System_140CFBB60* pLink = pSystem->pNext;
    return pLink ? (System_140CFBB60*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFBB60(unsigned long long nHandle64, Entry_140CFBB60** ppEntry)
{
    const unsigned long long& nHandle64Ref = nHandle64;
    unsigned int nHandle = (unsigned int)nHandle64Ref;
    unsigned int nSerial = static_cast<unsigned short>(nHandle64Ref);
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    Entry_140CFBB60** const& ppEntryRef = ppEntry;
    if (nSerial != 0)
    {
        System_140CFBB60* pHead = (System_140CFBB60*)g_00000001418A95B8->pFirst;
        for (System_140CFBB60* pSystem = NextSystem_140CFBB60(pHead); pSystem != pHead; pSystem = NextSystem_140CFBB60(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFBB60* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFBB60* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntryRef = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

int sub_0000000140D153E0(Entry_140CFBB60* pEntry, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8);   // 0x0000000140D153E0

// Resolve the channel handle before passing the eight values to the channel entry.
// 0x0000000140CFBB60
static __declspec(noinline) int sub_0000000140CFBB60(unsigned long long nHandle, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8)
{
    Entry_140CFBB60* pEntry;
    int nError = FindEntry_140CFBB60(nHandle, &pEntry);
    if (nError != 0)
        return nError;
    return sub_0000000140D153E0(pEntry, f1, f2, f3, f4, f5, f6, f7, f8);
}
}

// 0x140CFBA20's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140CFBA20 {
// Resolves a handle (type in the top 4 bits, slot index in bits 16-27, serial in the low 16)
// to its system's slot and validates it; returns an error code when the handle is stale or unknown (as in 0x140CFB750).

struct Object_140CFBA20
{
    char pad0x00[0x48];
    unsigned char nFlags;           // 0x48
};

struct Entry_140CFBA20
{
    char pad0x000[0x70];
    void* pData;                    // 0x70
    char pad0x078[0x18];
    Object_140CFBA20* pObject;      // 0x90
    char pad0x098[0x78];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x88];
    int nValue;                     // 0x19C
    char pad0x1A0[0x100];
};

struct System_140CFBA20
{
    char pad0x0000[0x08];
    System_140CFBA20* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFBA20* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFBA20* NextSystem_140CFBA20(System_140CFBA20* pSystem)
{
    System_140CFBA20* pLink = pSystem->pNext;
    return pLink ? (System_140CFBA20*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFBA20(void* pHandle, Entry_140CFBA20** ppEntry, Entry_140CFBA20** ppEntries)
{
    unsigned int nHandle = (unsigned int)(unsigned long long)pHandle;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFBA20* pHead = (System_140CFBA20*)g_00000001418A95B8->pFirst;
        for (System_140CFBA20* pSystem = NextSystem_140CFBA20(pHead); pSystem != pHead; pSystem = NextSystem_140CFBA20(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFBA20* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFBA20* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                *ppEntries = pEntries;
                return 0;
            }
        }
    }
    return 0x24;
}

// Resolves the handle to its slot and reads the slot's value, which needs the slot's object to be ready (flag 0x10);
// a failed lookup also clears *pValue.
// 0x0000000140CFBA20
static __declspec(noinline) int sub_0000000140CFBA20(void* pHandle, int* pValue)
{
    Entry_140CFBA20* pEntry;
    Entry_140CFBA20* pEntries;
    int nResult = FindEntry_140CFBA20(pHandle, &pEntry, &pEntries);
    if (nResult != 0)
    {
        if (pValue)
            *pValue = 0;
        return nResult;
    }
    Object_140CFBA20* pObject = pEntry->pObject;
    if (!pObject)
        nResult = 0x24;
    else if (pObject->nFlags & 0x10)
        nResult = 0x2e;
    else if (!pValue)
        nResult = 0x25;
    else
        *pValue = pEntry->nValue;
    return nResult;
}
}
#include <atomic>
// The shared pointer's control block.
struct RefCount
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C
};
struct Vector_140D15C50
{
    float x;
    float y;
    float z;
};

struct Key_140CFC9C0;
struct Rolloff
{
    const Key_140CFC9C0* pKeys;             // 0x00
    int nKeys;                              // 0x08
};
struct RolloffPointer
{
    const Rolloff* pKeys;                   // 0x00
};
// One bit for each of a sound's settings.
struct SettingBits
{
    unsigned int aBits[1];

    bool Test(unsigned long long nBit) const { return (aBits[nBit >> 5] & (1u << (nBit & 0x1F))) != 0; }
};
struct Source
{
    unsigned long long nHandle;             // 0x00
    int nGroup;                             // 0x08
    float fPriority;                        // 0x0C
    unsigned int nPositionUnit;             // 0x10
    unsigned int nPosition;                 // 0x14
    float fPitch;                           // 0x18
    float fSpread;                          // 0x1C
    float fVolume;                          // 0x20
    float f24;                              // 0x24
    float f28;                              // 0x28
    int nLoops;                             // 0x2C
    unsigned int nLoopStart;                // 0x30
    unsigned int nLoopEnd;                  // 0x34
    int nStartUnit;                         // 0x38
    int nEndUnit;                           // 0x3C
    Vector_140D15C50 tPosition;             // 0x40
    Vector_140D15C50 tVelocity;             // 0x4C
    Vector_140D15C50 tCone;                 // 0x58
    float fMinDistance;                     // 0x64
    float fMaxDistance;                     // 0x68
    char unk0x6C[4];
    const RolloffPointer* pRolloff;         // 0x70
    char unk0x78[8];
    float aLevels[8];                       // 0x80
    bool bStopped;                          // 0xA0
    SettingBits tChanged;                   // 0xA4
    SettingBits tSet;                       // 0xA8
};
struct SoundFile
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual int GetDefaultsNow(float* pfValue, float* p3, void* p4, void* p5);   // 0x50
    char unk0x008[0x1B8];
    int nOpenState;                         // 0x1C0

    bool IsReady() const { return nOpenState == 0 || nOpenState == 7; }
    int GetDefaults(float* pfValue, void* p3) { return IsReady() ? GetDefaultsNow(pfValue, nullptr, nullptr, nullptr) : 0x36; }
};
struct SoundData
{
    char unk0x00[0x10];
    SoundFile* pFile;                       // 0x10
};
struct Entry
{
    char unk0x00[8];
    RefCount* pRep;                         // 0x08
    Source* pSource;                        // 0x10
    char unk0x18[8];
    SoundData* pData;                       // 0x20
};
// A reference to an entry.
struct EntryRef
{
    Entry* pEntry;

    bool IsEmpty() const { return pEntry->pRep ? pEntry->pRep->nUses.load() == 0 : true; }
};
struct Channel_Group;
struct GroupPtr { void* pGroup; RefCount* pRep; };
struct Owner_140CD5180
{
    char unk0x000[0x158];
    GroupPtr* pGroups;                      // 0x158
    unsigned long long nGroups;             // 0x160
};
__forceinline int call_140CFD040(unsigned long long a0, bool* a1) { return (int)callee_140CFD040::sub_0000000140CFD040(a0, a1); }
int sub_0000000140CFB750(unsigned long long nHandle, float fSpeed);   // 0x0000000140CFB750
int sub_0000000140CFB550(unsigned long long nHandle, float fVolume);   // 0x0000000140CFB550
// iblis: differs this call sets the volume in xmm1 as well (0x140CD52C0), an argument that the body never reads
int sub_0000000140CFCB50(unsigned long long nHandle, float fAngle);   // 0x0000000140CFCB50
int sub_0000000140CFB950(unsigned long long nHandle, float fSpeed);   // 0x0000000140CFB950
int sub_0000000140CFCDB0(unsigned long long nHandle, float fGain);   // 0x0000000140CFCDB0
int sub_0000000140CFBF80(unsigned long long nHandle, unsigned int nValue, unsigned int nUnit);   // 0x0000000140CFBF80
int sub_0000000140CFD130(unsigned long long nHandle, int nValue);   // 0x0000000140CFD130
int sub_0000000140CFD220(unsigned long long nHandle, int nValue);   // 0x0000000140CFD220
__forceinline int call_140CFBE70(unsigned long long a0, unsigned int a1) { return (int)callee_140CFBE70::sub_0000000140CFBE70(a0, a1); }
__forceinline int call_140CFD440(unsigned long long a0, unsigned int a1, int a2, unsigned int a3, int a4) { return (int)callee_140CFD440::sub_0000000140CFD440(a0, a1, a2, a3, a4); }
__forceinline int call_140CFC1C0(unsigned long long a0, void* a1) { return (int)callee_140CFC1C0::sub_0000000140CFC1C0(a0, a1); }
__forceinline int call_140CFC3B0(unsigned long long a0, const Vector_140D15C50* a1, const Vector_140D15C50* a2) { return (int)callee_140CFC3B0::sub_0000000140CFC3B0(a0, (const callee_140CFC3B0::Vector_140D15C50*)a1, (const callee_140CFC3B0::Vector_140D15C50*)a2); }
int sub_0000000140CFC860(unsigned long long nHandle, const Vector_140D15C50* pPosition);   // 0x0000000140CFC860
int sub_0000000140CFC4B0(unsigned long long nHandle, float fMin, float fMax);   // 0x0000000140CFC4B0
__forceinline int call_140CFC9C0(unsigned long long a0, const Key_140CFC9C0* a1, int a2) { return (int)callee_140CFC9C0::sub_0000000140CFC9C0(a0, (const callee_140CFC9C0::Key_140CFC9C0*)a1, a2); }
__forceinline int call_140CFBB60(unsigned long long a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8) { return (int)callee_140CFBB60::sub_0000000140CFBB60(a0, a1, a2, a3, a4, a5, a6, a7, a8); }
__forceinline int call_140CFBA20(unsigned long long a0, float* a1) { return (int)callee_140CFBA20::sub_0000000140CFBA20((void*)a0, (int*)a1); }

// Whether a handle still names a channel.
inline bool IsValid(unsigned long long nHandle)
{
    bool bPlaying = false;
    const int nResult = call_140CFD040(nHandle, &bPlaying);
    return nResult != 0xB && nResult != 0x24;
}

// Hands the sound engine every setting that changed, or that was ever set when bAll says so.
// 0x0000000140CD5180
bool sub_0000000140CD5180(Owner_140CD5180* pOwner, EntryRef* pRef, bool bAll)
{
    Source* pSource = pRef->pEntry->pSource;
    if (!pSource)
        return false;
    SoundData* pData = pRef->pEntry->pData;
    if (!pData)
        return false;
    SoundFile* pFile = pData->pFile;
    if (!pFile)
        return false;
    const unsigned long long nHandle = pSource->nHandle;
    if (!nHandle || pSource->bStopped)
        return true;
    // Not original: one variable for the three values asked for, which gives them the one stack slot they have.
    union
    {
        bool bPlaying;
        float fValue;
    };
    bPlaying = false;
    const int nResult = call_140CFD040(nHandle, &bPlaying);
    if (nResult == 0xB || nResult == 0x24)
        return true;
    for (int nSetting = 0; nSetting < 23; ++nSetting)
    {
        if (!pSource->tChanged.Test(nSetting) && !(bAll && pSource->tSet.Test(nSetting)))
            continue;
        switch (nSetting)
        {
        case 0:
        {
            fValue = 1.0f;
            if (pFile->GetDefaults(&fValue, nullptr) != 0)
                return false;
            const float fNew = fValue * pSource->fPitch;
            const unsigned long long nChannel = pSource->nHandle;
            fValue = fNew;
            sub_0000000140CFB750(nChannel, fNew);
            break;
        }
        case 2:
            sub_0000000140CFB550(pSource->nHandle, pSource->fVolume);
            break;
        case 3:
            sub_0000000140CFCB50(pSource->nHandle, pSource->f24);
            break;
        case 1:
            sub_0000000140CFB950(pSource->nHandle, pSource->fSpread);
            break;
        case 4:
            sub_0000000140CFCDB0(pSource->nHandle, pSource->f28);
            break;
        case 9:
            sub_0000000140CFBF80(pSource->nHandle, pSource->nPosition, pSource->nPositionUnit);
            break;
        case 5:
            if (sub_0000000140CFD130(pSource->nHandle, pSource->nLoops != 0 ? 2 : 1) != 0)
                continue;
            sub_0000000140CFD220(pSource->nHandle, pSource->nLoops);
            break;
        case 7:
            call_140CFBE70(pSource->nHandle, 256 - static_cast<int>(pSource->fPriority * 256.0f));
            break;
        case 6:
            if (call_140CFD440(pSource->nHandle, pSource->nLoopStart, pSource->nStartUnit, pSource->nLoopEnd, pSource->nEndUnit) != 0)
                continue;
            break;
        case 8:
            if (static_cast<unsigned int>(pSource->nGroup) >= pOwner->nGroups)
                continue;
            call_140CFC1C0(pSource->nHandle, pOwner->pGroups[pSource->nGroup].pGroup);
            break;
        case 12:
            call_140CFC3B0(pSource->nHandle, &pSource->tPosition, nullptr);
            break;
        case 13:
            call_140CFC3B0(pSource->nHandle, nullptr, &pSource->tVelocity);
            break;
        case 14:
            sub_0000000140CFC860(pSource->nHandle, &pSource->tCone);
            break;
        case 15:
            sub_0000000140CFC4B0(pSource->nHandle, pSource->fMinDistance, pSource->fMaxDistance);
            break;
        case 16:
            if (pSource->pRolloff && pSource->pRolloff->pKeys)
                call_140CFC9C0(pSource->nHandle, pSource->pRolloff->pKeys->pKeys, pSource->pRolloff->pKeys->nKeys);
            break;
        case 10:
        {
            call_140CFBB60(pSource->nHandle, pSource->aLevels[0], pSource->aLevels[1], pSource->aLevels[2], pSource->aLevels[3], pSource->aLevels[4], pSource->aLevels[5], pSource->aLevels[6], pSource->aLevels[7]);
            const unsigned long long nChannel = pSource->nHandle;
            fValue = 0.0f;
            call_140CFBA20(nChannel, &fValue);
            sub_0000000140CFB950(pSource->nHandle, fValue);
            break;
        }
        case 11:
            call_140CFBB60(pSource->nHandle, pSource->aLevels[0], pSource->aLevels[1], pSource->aLevels[2], pSource->aLevels[3], pSource->aLevels[4], pSource->aLevels[5], pSource->aLevels[6], pSource->aLevels[7]);
            break;
        }
    }
    pSource->tChanged.aBits[0] = 0;
    return true;
}
