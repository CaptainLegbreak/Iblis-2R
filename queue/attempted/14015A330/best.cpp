// Inferred optional Settings lock/value carrier, observed 24-byte value plus engaged byte.
struct D2CriticalSectionStrc;
struct D2LockStrc{D2CriticalSectionStrc*pSection;};
struct D2FileTimeStrc{unsigned int lo,hi;};
struct OptionalShared_140095950{union{struct{D2LockStrc lock;void*rep;void*object;};char storage[24];};bool engaged;};
void sub_0000000140090F10(D2FileTimeStrc,D2LockStrc&); // 0x0000000140090F10
void sub_0000000140095950(OptionalShared_140095950*); // 0x0000000140095950
void* sub_00000001407CA910(); // 0x00000001407CA910
OptionalShared_140095950* sub_00000001407CB6D0(void*,OptionalShared_140095950*,int,const char*); // 0x00000001407CB6D0
struct Entry{unsigned long long a,b,count;};
Entry* sub_00000001407C9B70(void*,const char*,int); // 0x00000001407C9B70
extern int g_0000000141EBE5EC; // 0x0000000141EBE5EC
extern "C" __declspec(dllimport) void LeaveCriticalSection(D2CriticalSectionStrc*);
// Non-original names/explicit physical hidden-output ABI. Optional extent is proven by verified095950.
// 0x000000014015A330
bool sub_000000014015A330(){int setting=g_0000000141EBE5EC;char storage[32];auto& value=*reinterpret_cast<OptionalShared_140095950*>(storage);auto result=sub_00000001407CB6D0(sub_00000001407CA910(),&value,setting,"Settings");bool found;if(value.engaged){using Wait=void(*)(void*,D2LockStrc&);reinterpret_cast<Wait>(sub_0000000140090F10)(result,value.lock);auto entry=sub_00000001407C9B70(value.object,"Custom.key",0);if(entry&&entry->count>0){found=true;LeaveCriticalSection(value.lock.pSection);}else{found=false;LeaveCriticalSection(value.lock.pSection);}}else{found=false;}sub_0000000140095950(&value);return found;}


