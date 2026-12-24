#include "D2Assert.h"
#include <string.h>

struct Lock_140BC8ED0;
struct Guard_140BC8ED0
{
    Lock_140BC8ED0* reader;                 // 0x00
    bool ownsReader;                        // 0x08
    char gap09[7];
    Lock_140BC8ED0* writer;                 // 0x10
    bool ownsWriter;                        // 0x18
    char gap19[7];
    unsigned kind;                          // 0x20
    unsigned mode;                          // 0x24
    bool dirty;                             // 0x28
};
bool sub_0000000140BC8ED0(Guard_140BC8ED0* p, Lock_140BC8ED0* q);   // 0x0000000140BC8ED0


struct UnknownFields_140BCEBB0
{
    void* pFields;                          // 0x00

    UnknownFields_140BCEBB0() : pFields(nullptr) {}
    ~UnknownFields_140BCEBB0();   // 0x0000000140A02FE0
};
extern void* g_00000001416DE220[];   // 0x00000001416DE220

// A generated protobuf message: three numbers.
struct Message_140BCEBB0
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140BCEBB0 tUnknown;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18
    unsigned int& nId() { return aFields[0]; }
    unsigned int& nKind() { return aFields[1]; }
    unsigned int& nLimit() { return aFields[2]; }

    __forceinline Message_140BCEBB0() : pVtbl(g_00000001416DE220) { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    __forceinline ~Message_140BCEBB0() { pVtbl = g_00000001416DE220; }
    void set_id(unsigned int n) { aHasBits[0] |= 1; nId() = n; }
    void set_kind(unsigned int n) { aHasBits[0] |= 2; nKind() = n; }
    void set_limit(unsigned int n) { aHasBits[0] |= 4; nLimit() = n; }
};


// The record of a tracked game account; only the fields read here.
struct Time_140BCEBB0
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08

    Time_140BCEBB0(const Time_140BCEBB0& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            nValue = o.nValue;
    }
};
struct Entry_140BCEBB0
{
    unsigned long long nId;                 // 0x00
    unsigned int nProgram;                  // 0x08
    unsigned int nRegion;                   // 0x0C
    char unk0x10[0x48 - 0x10];
    Time_140BCEBB0 tTime;                   // 0x48
    char unk0x58[0x90 - 0x58];
    bool bActive;                           // 0x90
    char unk0x91[0x98 - 0x91];
};

struct Store_140BCEBB0
{
    char unk0x000[0x1E188];
    Entry_140BCEBB0* pEntries;              // 0x01E188

    int sub_0000000140BCEBB0(const unsigned long long& nLeft, unsigned long long nRight);
};

// 0, 1 or 2 as the left side is below, equal to or above the right one.
inline bool operator<(const Time_140BCEBB0& tLeft, const Time_140BCEBB0& tRight)
{
    if (!tRight.bHasValue)
        return false;
    if (!tLeft.bHasValue)
        return true;
    return tLeft.nValue < tRight.nValue;
}
inline bool operator==(const Time_140BCEBB0& tLeft, const Time_140BCEBB0& tRight)
{
    if (tLeft.bHasValue != tRight.bHasValue)
        return false;
    if (!tLeft.bHasValue)
        return true;
    return tLeft.nValue == tRight.nValue;
}
inline int Order(const Time_140BCEBB0 tLeft, const Time_140BCEBB0 tRight)
{
    if (tLeft < tRight)
        return 0;
    if (tLeft == tRight)
        return 1;
    return 2;
}
inline int Order3(unsigned long long nLeft, unsigned long long nRight)
{
    return nLeft < nRight ? 0 : (nLeft == nRight ? 1 : 2);
}
inline int Order(const Message_140BCEBB0& tKey, const Entry_140BCEBB0& tEntry)
{
    if (!tEntry.bActive)
        return 0;
    int nOrder = Order3(tKey.aFields[0], tEntry.nId);
    if (nOrder != 1)
        return nOrder;
    nOrder = Order3((unsigned int)tKey.aFields[1], (unsigned int)tEntry.nRegion);
    if (nOrder != 1)
        return nOrder;
    return Order3((unsigned int)tKey.aFields[2], (unsigned int)tEntry.nProgram);
}

// Orders two tracked accounts for the least recently used list: by their time, then by their handle. 2 when the left
// one has no time.
// 0x0000000140BCEBB0
int Store_140BCEBB0::sub_0000000140BCEBB0(const unsigned long long& nLeft, unsigned long long nRight)
{
    const Entry_140BCEBB0& tLeft = pEntries[nLeft];
    if (!tLeft.bActive || !tLeft.tTime.bHasValue)
        return 2;
    const Entry_140BCEBB0& tRight = pEntries[nRight];
    int nOrder = 0;
    if (tRight.bActive && tRight.tTime.bHasValue)
        nOrder = Order(tLeft.tTime, tRight.tTime);
    if (nOrder != 1)
        return nOrder;
    Message_140BCEBB0 tKey;
    tKey.set_id((unsigned int)tLeft.nId);
    tKey.set_kind(tLeft.nRegion);
    tKey.set_limit(tLeft.nProgram);
    return Order(tKey, tRight);
}
