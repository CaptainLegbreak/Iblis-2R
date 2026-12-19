struct StringRange_14035EB80 { const char* pBegin; const char* pEnd; };
struct IEventSink_14035EB80 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_14035EB80*); };
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
struct Target_14035EB80 { int nId; };
struct D2UnitStrc { int dwUnitType; char gap[4]; unsigned int dwUnitId; };
void sub_000000014035FA10(Target_14035EB80* pTarget); // 0x000000014035FA10
#pragma pack(push, 1)
struct PacketUnitState { unsigned char nHeader; unsigned char nType; unsigned char nFlag; unsigned int nId; unsigned int nValue; };
#pragma pack(pop)
// Unit accessors retain the real integer return types before packet narrowing.
inline int UNITS_GetUnitType(D2UnitStrc* pUnit) { if (!pUnit) return 6; return pUnit->dwUnitType; }
inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit) { if (!pUnit) return -1; return pUnit->dwUnitId; }
// 0x000000014035D760
void sub_000000014035D760(Target_14035EB80* pTarget, D2UnitStrc* pUnit)
{
    PacketUnitState packet;
    packet.nFlag = 0;
    packet.nValue = 0;
    packet.nHeader = 0x47;
    packet.nType = UNITS_GetUnitType(pUnit);
    packet.nId = UNITS_GetUnitId(pUnit);
    if (pTarget)
    {
        sub_000000014035FA10(pTarget);
        StringRange_14035EB80 range = {reinterpret_cast<const char*>(&packet), reinterpret_cast<const char*>(&packet)+sizeof(packet)};
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &range);
    }
}
