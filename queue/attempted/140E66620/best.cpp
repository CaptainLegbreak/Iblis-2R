extern "C" __declspec(dllimport) int SetEvent(void*);
struct Payload_140E66620{void*data[37];};struct Owner_140E66620{char pad[0xd8];void*event;};
// 0x0000000140E66620
int sub_0000000140E66620(Owner_140E66620*o,const Payload_140E66620*p){Payload_140E66620 snapshot=*p;return SetEvent(o->event);}
