// 0x0000000140092400  D2Client debug
// D2R-only (the Terror Zones debug panel calls it): sends a debug request (command 0x15, subcommand 1) with a name
// (copied into the packet's 256-byte text field) through a D2RCore-redirected sender. The name arrives as a blz
// string by value, so this function destroys it (frees its heap buffer unless it is inline).

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator(); // 0x00000001412063C0

struct BlzString
{
    const char* szData;                                // +0x00
    unsigned long long nSize;                          // +0x08
    long long nCapacity;                               // +0x10 (sign bit: inline storage)

    ~BlzString()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = const_cast<char*>(szData);
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DebugTextPacket
{
    unsigned char nPacketId;                           // +0x000
    unsigned char nSubId;                              // +0x001
    char pad002[0x0B - 0x02];
    char szText[0x100];                                // +0x00B
    char pad10B[0x148 - 0x10B];
};

void sub_0000000141227840(char* szDest, unsigned long long nCount, const char* szSource);   // 0x0000000141227840
// Call redirected by D2RLoader to D2RCore; the original callee (the client packet sender) is unknown.
void sub_000000014009244E_Unknown(D2DebugTextPacket* pPacket);

// 0x0000000140092400
void sub_0000000140092400(BlzString sName)
{
    D2DebugTextPacket tPacket = {};
    tPacket.nPacketId = 0x15;
    tPacket.nSubId = 0x01;
    sub_0000000141227840(tPacket.szText, sizeof(tPacket.szText), sName.szData);
    sub_000000014009244E_Unknown(&tPacket);
}
