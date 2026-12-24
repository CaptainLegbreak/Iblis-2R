#include <cstring>
extern void**g_0000000141C1DCD0; // 0x0000000141C1DCD0
using Free_8C5D50=void(*)(void*,void*);
struct Array_8B5800{int*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;int storage[300];};
Array_8B5800* sub_0000000140844400(Array_8B5800*,const Array_8B5800*); // 0x0000000140844400
struct Snapshot{float matrix[16];Array_8B5800 array;~Snapshot(){if(*reinterpret_cast<const long long*>(reinterpret_cast<const char*>(&array)+16)>=0&&array.data)((Free_8C5D50)g_0000000141C1DCD0[4])(&g_0000000141C1DCD0,array.data);}};
struct Object{void* vptr;float matrix[16];Array_8B5800 array;};struct Other{Object* p;};
struct Query_140842640;
struct Result_140842640;
bool sub_0000000140842640(const Query_140842640* pQuery, Result_140842640* pResult);   // 0x0000000140842640
// non-original: signed full capacity-word view tests the canonical ownership high bit without materializing a64-bit mask.
// Inferred immutable matrix/inline-array snapshot comparison; canonical300-int inline capacity proven in8B5800.
// 0x0000000140854850
bool sub_0000000140854850(const Object* self,const Other* other){Snapshot snapshot;std::memcpy(snapshot.matrix,self->matrix,64);sub_0000000140844400(&snapshot.array,&self->array);return sub_0000000140842640((const Query_140842640*)&snapshot, (Result_140842640*)(reinterpret_cast<const char*>(other->p)+0x40));}

