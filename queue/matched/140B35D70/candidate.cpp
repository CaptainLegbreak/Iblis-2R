extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
struct Allocator_140B35D70{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};struct Link_140B35D70{Link_140B35D70*next,*prev;};struct Item_140B35D70{void*pad;Link_140B35D70 link;};struct Owner_140B35D70{void*pad;Allocator_140B35D70*allocator;char gap[0x408-16];char critical[0x34];bool enabled;};
struct Lock_140B35D70{void*p;Lock_140B35D70(void*q):p(q){EnterCriticalSection(p);}~Lock_140B35D70(){LeaveCriticalSection(p);}};
// non-original: inferred intrusive link and scoped critical-section model.
// 0x140B35D70
bool sub_0000000140B35D70(Owner_140B35D70*o,Item_140B35D70*item){if(!o->enabled||!item)return false;Lock_140B35D70 lock(o->critical);auto link=&item->link;if(link->next==link&&link->prev==link){o->allocator->Free(item);return false;}link->prev->next=link->next;link->next->prev=link->prev;link->prev=link;link->next=link;return true;}
