// Source by chat 2r-mkh0 (esk), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct HeapAllocator { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct D2UnitEvent { int nUnknown; int nType; int nId; char gap[0x20-0xC]; D2UnitEvent* pPrevious; D2UnitEvent* pNext; };
struct D2UnitStrc { char unknown[0xE0]; D2UnitEvent* pEvents; };
// 0x00000001401453B0
static __declspec(noinline) void sub_00000001401453B0(D2UnitStrc* pUnit, void* pUnused, int nId)
{
    if (!pUnit) return;
    D2UnitEvent* pEvent = pUnit->pEvents;
    while (pEvent)
    {
        D2UnitEvent* pNext = pEvent->pNext;
        if (pEvent->nType == 1 && pEvent->nId == nId)
        {
            if (pEvent->pPrevious) pEvent->pPrevious->pNext = pNext;
            else pUnit->pEvents = pNext;
            if (pEvent->pNext) pEvent->pNext->pPrevious = pEvent->pPrevious;
            sub_00000001407D0100();
            reinterpret_cast<HeapAllocator*>((char*)&allocator)->Free(pEvent);
        }
        pEvent = pNext;
    }
}

// Verified event-removal body exposed privately to model LTCG unused formal knowledge.
struct Unit;
struct D2UnitStrc;
struct Unit_140254A60;
struct Entry_140254A60;
struct Record_1401B75D0 { char aData[0x44]; };
Unit* sub_000000014006DD30(int,int); // 0x000000014006DD30
Record_1401B75D0* sub_00000001401B75D0(unsigned char,int); // 0x00000001401B75D0
Entry_140254A60* sub_0000000140254A60(Unit_140254A60*,int); // 0x0000000140254A60

void sub_00000001401CEBF0(D2UnitStrc*,int); // 0x00000001401CEBF0
typedef void (*SkillCallback)(D2UnitStrc*,int);
extern SkillCallback const g_0000000141628D90[]; // 0x0000000141628D90
// non-original: packet and record prefix views inferred from their observed fields.
struct Packet_140102490 { unsigned char opcode,type; unsigned short skill; int unitId; };
// 0x0000000140102490
void sub_0000000140102490(Packet_140102490* packet) {
 auto unit=(D2UnitStrc*)sub_000000014006DD30(packet->unitId,packet->type);
 if(unit) {
  int skill=packet->skill;
  auto record=sub_00000001401B75D0(*((unsigned char*)unit+0x1BD),skill);
  if(record) {
   short operation=*(short*)(record->aData+0x1C);
   if((unsigned short)operation<=29) {
    auto callback=g_0000000141628D90[operation];
    if(callback) callback(unit,skill);
   }
   if(*(short*)(record->aData+0x30)>=0 && sub_0000000140254A60((Unit_140254A60*)unit,skill))
    sub_00000001401453B0(unit,nullptr,skill);
  }
  sub_00000001401CEBF0(unit,skill);
 }
}

