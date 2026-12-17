extern "C" __declspec(dllimport) int SetEvent(void*);
struct Payload_140EEA950{void*data[37];};struct Owner_140EEA950{char pad[0xd8];void*event;};
// 0x0000000140EEA950
int sub_0000000140EEA950(Owner_140EEA950*o,const Payload_140EEA950*p){Payload_140EEA950 snapshot=*p;return SetEvent(o->event);}
