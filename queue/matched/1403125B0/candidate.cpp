struct StringRange_140313930 { const char* pBegin; const char* pEnd; };
struct IEventSink_140313930 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_140313930*); };
extern char g_0000000141915830[]; // 0x0000000141915830
struct Target_140313930 { int nId; };
struct D2UnitStrc { int dwUnitType; char gap[4]; unsigned int dwUnitId; };
void sub_00000001403147B0(Target_140313930* pTarget); // 0x00000001403147B0
#pragma pack(push, 1)
struct PacketUnitState { unsigned char nHeader; unsigned char nType; unsigned char nFlag; unsigned int nId; unsigned int nValue; };
#pragma pack(pop)
// Unit accessors retain the real integer return types before packet narrowing.
inline int UNITS_GetUnitType(D2UnitStrc* pUnit) { if (!pUnit) return 6; return pUnit->dwUnitType; }
inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit) { if (!pUnit) return -1; return pUnit->dwUnitId; }
// 0x00000001403125B0
void sub_00000001403125B0(Target_140313930* pTarget, D2UnitStrc* pUnit)
{
    PacketUnitState packet;
    packet.nValue = 0;
    packet.nHeader = 0x48;
    packet.nFlag = 0;
    packet.nType = UNITS_GetUnitType(pUnit);
    packet.nId = UNITS_GetUnitId(pUnit);
    if (pTarget)
    {
        sub_00000001403147B0(pTarget);
        StringRange_140313930 range = {reinterpret_cast<const char*>(&packet), reinterpret_cast<const char*>(&packet)+sizeof(packet)};
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &range);
    }
}
