struct Entry_1401F4220;struct Node_1401F4CE0;
struct Owner2388B0{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Slot6();virtual void Slot7();virtual int Ready();char table[1];};
int sub_00000001401F4660(void*,const char*,char*); // 0x00000001401F4660
Entry_1401F4220* sub_00000001401F48F0(void*,void*); // 0x00000001401F48F0
void sub_00000001401F4CE0(void*,Node_1401F4CE0*); // 0x00000001401F4CE0
void sub_00000001401F47C0(void*); // 0x00000001401F47C0
// Non-original live virtual owner/table prefix. Native239310/239990 bodies do not read first formal; calls retain genuine declared pointer slots for owner review of dropped setup.
// 0x00000001401F3C00
int sub_00000001401F3C00(Owner2388B0* owner,const char* text){if(text&&*text&&owner->Ready()){char key[256]={};sub_00000001401F4660(owner,text,key);if(*key){auto entry=sub_00000001401F48F0(owner->table,key);if(entry){sub_00000001401F4CE0( nullptr,(Node_1401F4CE0*)entry);sub_00000001401F47C0(reinterpret_cast<void*>(owner));return 1;}}}return 0;}
