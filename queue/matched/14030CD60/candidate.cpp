#include "D2Assert.h"
struct Record_140214DE0{char data[0x1C0];};
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
struct D2GameStrc;
struct D2UnitStrc;
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0
struct Monster357F80{char p0[0x9C];unsigned char value;};
struct Unit357F80{int type;unsigned classId;char p8[8];Monster357F80* monster;char p18[0xC0];void* inventory;char pE0[0xDD];unsigned char version;};
struct Pointers357F80{void** data;unsigned long long size;};
struct Restore357F80{unsigned char value;char p1[15];Unit357F80* unit;};
struct Restores357F80{Restore357F80* data;unsigned long long size;};
struct Scope357F80{Unit357F80** unit;Pointers357F80* pointers;Restores357F80* restores;bool active;};
// Non-original minimal scope/array/monster prefixes for the observed conditional rollback.
// 0x000000014030CD60
void sub_000000014030CD60(Scope357F80* scope){if(scope->active){auto unit=*scope->unit;D2_ASSERT(unit);auto inventory=unit->inventory;auto pointers=scope->pointers;for(auto p=pointers->data,end=p+pointers->size;p!=end;++p)Remove((D2GameStrc*)inventory, (D2UnitStrc*)(*p));auto restores=scope->restores;for(auto p=restores->data,end=p+restores->size;p!=end;++p){auto unit=p->unit;auto value=p->value;if(unit && sub_0000000140214DE0(unit->version,unit->classId)->data[0x1BD])unit->monster->value=value;}}}
