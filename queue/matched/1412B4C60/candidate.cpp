
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Node_140084B00;
struct Map_140084B00{unsigned long long nBuckets;Node_140084B00** ppBuckets;};
void sub_0000000140084B00(Map_140084B00*); // 0x0000000140084B00
struct String_1412B4C60{void* pData;unsigned long long nSize;long long nCapacity;char aInline[16];~String_1412B4C60(){if(nCapacity>=0){void* p=pData;sub_0000000140B3AC60()->Free(p);}}};
struct OwnedMap_1412B4C60:Map_140084B00{~OwnedMap_1412B4C60(){sub_0000000140084B00(this);}};
struct Object_1412B4C60{String_1412B4C60 first;char unknown28[8];String_1412B4C60 second;OwnedMap_1412B4C60 map;char unknown68[16];String_1412B4C60 third;char unknownA0[8];String_1412B4C60 fourth;~Object_1412B4C60();};
// 0x00000001412B4C60
Object_1412B4C60::~Object_1412B4C60(){}
