extern "C" long _InterlockedExchangeAdd(long volatile*,long);
#pragma intrinsic(_InterlockedExchangeAdd)
extern long volatile g_0000000141EBB248; // 0x0000000141EBB248
struct Entry{char prefix[0x10];unsigned type;};
Entry* sub_000000014107B220(void*,unsigned,unsigned); // 0x000000014107B220
struct Provider{virtual void Slot0();virtual Entry* Fallback();};
inline bool IsType(const Entry* value){static const unsigned type=static_cast<unsigned>(_InterlockedExchangeAdd(&g_0000000141EBB248,1));return value->type==type;}
// Inferred typed lookup with unique static type registration and virtual fallback.
// 0x0000000140FC6D30
Entry* sub_0000000140FC6D30(Provider* self,void* context,unsigned first,unsigned second){auto value=sub_000000014107B220(context,first,second);if(value){if(IsType(value))return value;}return self->Fallback();}



