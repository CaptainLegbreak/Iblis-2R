struct Entry_140238ED0;struct Node_140239990;
struct Owner2388B0{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Slot6();virtual void Slot7();virtual int Ready();char table[1];};
int sub_0000000140239310(void*,const char*,char*); // 0x0000000140239310
Entry_140238ED0* sub_00000001402395A0(void*,void*); // 0x00000001402395A0
void sub_0000000140239990(void*,Node_140239990*); // 0x0000000140239990
void sub_0000000140239470(void*); // 0x0000000140239470
// Non-original live virtual owner/table prefix. Native239310/239990 bodies do not read first formal; calls retain genuine declared pointer slots for owner review of dropped setup.
// 0x00000001402388B0
int sub_00000001402388B0(Owner2388B0* owner,const char* text){if(text&&*text&&owner->Ready()){char key[256]={};sub_0000000140239310(owner,text,key);if(*key){auto entry=sub_00000001402395A0(owner->table,key);if(entry){sub_0000000140239990( nullptr,(Node_140239990*)entry);sub_0000000140239470(reinterpret_cast<void*>(owner));return 1;}}}return 0;}
