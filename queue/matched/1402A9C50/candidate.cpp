struct Point {unsigned short x,y;};
struct Entry {Point pos;int value4,tick,valueC,value10,value14,value18,value1C,value20,value24,ownerId;};
struct Controller {Entry entries[8];int index;bool active;};
struct Owner {char pad[8];int id;};
struct Object {unsigned short lowX,x,lowY,y;char pad8[8];int value10;char pad14[0x34];int value48;char pad4c[4];int value50;char pad54[0x1c];Owner* owner;char pad78[0x28];int valueA0;char padA4[4];int valueA8,valueAC,valueB0;char padB4[0x388-0xb4];Controller* controller;};
struct Settings_077F30 {char pad[12];int nState;};
extern Settings_077F30* g_0000000141E11688; // 0x0000000141E11688
// 0x00000001402A9C50
void sub_00000001402A9C50(Object* o){auto c=o->controller;if(c&&c->active){auto tick=c->entries[c->index].tick;if(tick&&tick!=g_0000000141E11688->nState)c->index=(c->index+1)%8;auto e=&c->entries[c->index];e->pos=Point{o->x,o->y};e->value4=o->value10;e->tick=g_0000000141E11688->nState;e->valueC=0;e->value10=o->valueA0;e->value14=o->valueA8;e->value18=o->valueAC;e->value1C=o->valueB0;e->value20=o->value50;e->value24=o->value48;e->ownerId=o->owner?o->owner->id:-1;}}
