// iblis: std:c++17
#include <atomic>
#include <optional>
// Non-original minimal shared event table; optional nearest timestamp has an uninitialized payload until its first selected event.
struct Event{long long time;char p[0x290];};struct Events{Event* data;unsigned long long count;};struct Control{virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void Delete();std::atomic<long> strong,weak;};
extern Events* g_0000000141D261B8; // 0x0000000141D261B8
extern Control* g_0000000141D261C0; // 0x0000000141D261C0
void sub_0000000140279BB0(); // 0x0000000140279BB0
struct Ref{Events* data;Control* control;~Ref(){if(control&&control->strong.fetch_sub(1)==1){control->Destroy();if(control->weak.fetch_sub(1)-1==0)control->Delete();}}};
// 0x000000014027A0E0
Event* sub_000000014027A0E0(long long time){if(!g_0000000141D261B8)sub_0000000140279BB0();Ref ref{g_0000000141D261B8,g_0000000141D261C0};if(ref.control){long count=ref.control->strong.load();if(count){do{if(ref.control->strong.compare_exchange_strong(count,count+1))break;}while(count);}if(!count)return nullptr;}Event* result=nullptr;std::optional<long long> nearest;if(ref.data){auto end=ref.data->data+ref.data->count;for(auto p=ref.data->data;p!=end;++p){auto current=p->time;if(time>=current)continue;if(nearest){if(*nearest<=current)continue;}else nearest.emplace();result=p;*nearest=current;}}return result;}
