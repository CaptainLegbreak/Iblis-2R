
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Node_140095510;
struct Map_140095510{unsigned long long nBuckets;Node_140095510** ppBuckets;};
void sub_0000000140095510(Map_140095510*); // 0x0000000140095510
struct String_14133B710{void* pData;unsigned long long nSize;long long nCapacity;char aInline[16];~String_14133B710(){if(nCapacity>=0){void* p=pData;sub_0000000140BB4BD0()->Free(p);}}};
struct OwnedMap_14133B710:Map_140095510{~OwnedMap_14133B710(){sub_0000000140095510(this);}};
struct Object_14133B710{String_14133B710 first;char unknown28[8];String_14133B710 second;OwnedMap_14133B710 map;char unknown68[16];String_14133B710 third;char unknownA0[8];String_14133B710 fourth;~Object_14133B710();};
// 0x000000014133B710
Object_14133B710::~Object_14133B710(){}
