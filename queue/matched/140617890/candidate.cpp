struct Notifier_140554A70;
void* sub_00000001406DB100(); // 0x00000001406DB100
void* sub_0000000140593AE0(void*); // 0x0000000140593AE0
void* sub_0000000140593F10(void*); // 0x0000000140593F10
Notifier_140554A70* sub_00000001405AB3B0(void*); // 0x00000001405AB3B0
void* sub_00000001405A6DB0(void*); // 0x00000001405A6DB0
Notifier_140554A70* sub_00000001405AB790(void*); // 0x00000001405AB790
struct Range_140617890{void* first;void* auxiliary;void* end;void* copyFirst;};
void sub_000000014061E9C0(Range_140617890*,int); // 0x000000014061E9C0
void sub_000000014061EB60(Range_140617890*,int); // 0x000000014061EB60
// Inferred two-range processing, preserving real getter order and iterator snapshots.
// 0x0000000140617890
void sub_0000000140617890(){auto owner=sub_00000001406DB100();{Range_140617890 range;range.first=sub_0000000140593AE0(owner);auto first=range.first;auto end=sub_0000000140593F10(owner);range.auxiliary=sub_00000001405AB3B0(owner);range.end=end;range.copyFirst=first;sub_000000014061E9C0(&range,0);}{Range_140617890 range;range.first=sub_00000001405A6DB0(owner);auto first=range.first;auto end=sub_0000000140593F10(owner);range.auxiliary=sub_00000001405AB790(owner);range.end=end;range.copyFirst=first;sub_000000014061EB60(&range,0);}}
