
## 2r-lanes0709-esk (esk), 2026-12-16 21:04:32

248vs257B event constructor/stack extent barrier shared with3D7330. Loop obtains nine selectorbytes from nullable unitdata+20, stops atfirstzero, dispatches then submits callback event. Null-safe index getter versus conditional pointer inert. Same unknown event full extent/lifetime and original uninitialized packet reservedbyte as previous function; never invent padding/fake destructor to fix frame. See3D7330 notes. Source is a hypothesis for further original-class recovery.

```cpp
// Callback and event-record ABI remain reconstructed; reserved payload byte is not initialized by retail.
struct Data {char pad[0x20];unsigned char indices[9];};
struct Game {int type;char pad[12];Data* data;};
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
inline unsigned char* Indices(Game* game) {if(!game->data)return nullptr;return game->data->indices;}
// 0x00000001403D7400
void sub_00000001403D7400(Game* game) {
 if(!game)return;
 if(game->type!=1)return;
 auto indices=Indices(game);
 if(!indices)return;
 Packet packet;
 for(long long i=0;i<9;++i) {
  auto index=indices[i];if(!index)break;
  if(auto handler=g_00000001419F2A50[index])handler(game,index,1);
  packet.kind=0;packet.index=index;
  Event event(g_0000000141732C48,sub_00000001403D7310,packet);
  sub_0000000140339F30(game,&event);
 }
}

```
