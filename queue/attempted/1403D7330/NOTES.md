
## 2r-lanes0709-esk (esk), 2026-12-16 21:00:53

193B20-diff best, reconstructed event dispatcher loops4 selectors. Original reads uninitialized reserved byte before loop from its local packet+2; candidate preserves uninitialized reserved-byte behavior but frame40 vs original60 and parameter-home packet location differ. Game/counter RBP/RSI vs RSI/RBP. Event descriptor observed fields: vtable0,callback8,packet10; full extent/lifetime unknown. Constructor versus aggregate initializer fixes callback/vtable ordering; value vsconstref packet inert. No invented suffix extent or fake destructor used to force frame. Need actual event class/packet lifetime source before exact. Candidate is hypothesis, not reliable complete event class.

```cpp
// Callback and event-record ABI remain reconstructed; reserved payload byte is not initialized by retail.
struct Game;
struct Packet {unsigned char kind;unsigned char index;unsigned char reserved;};
struct Event {const void* table;void (*callback)();Packet packet;
 Event(const void* t,void(*cb)(),Packet p) {callback=cb;packet=p;table=t;}
};
void sub_0000000140339F30(Game*,Event*); // 0x0000000140339F30
void sub_00000001403D7310(); // 0x00000001403D7310
extern const unsigned char g_000000014164C708[4]; // 0x000000014164C708
extern const char g_0000000141732C48[]; // 0x0000000141732C48
using Handler=void(*)(Game*,unsigned char,int);
extern Handler g_00000001419F2A50[]; // 0x00000001419F2A50
// 0x00000001403D7330
void sub_00000001403D7330(Game* game) {
 Packet packet;
 auto p=g_000000014164C708;
 for(unsigned long long remaining=4;remaining;--remaining,++p) {
  auto index=*p;
  if(auto handler=g_00000001419F2A50[index])handler(game,index,1);
  packet.kind=0;packet.index=index;
  Event event{g_0000000141732C48,sub_00000001403D7310,packet};
  sub_0000000140339F30(game,&event);
 }
}

```
