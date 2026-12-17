#include <intrin.h>
struct String_140035890;
struct View_140111C30;
struct Object_1405B6F60;
String_140035890* sub_0000000140111C30(String_140035890*,const View_140111C30*); // 0x0000000140111C30
void sub_00000001405B6F60(Object_1405B6F60*,Object_1405B6F60*); // 0x00000001405B6F60
struct Handle_140835860 {char unknown[0xC4];volatile long refs;};
// non-original: observed aggregate copy constructor, including shared-handle ownership.
struct Entry_140835860 {
 char text[0xB8];int value;unsigned char flag;char gap[3];Handle_140835860* handle;
 Entry_140835860(const Entry_140835860& other){
 sub_0000000140111C30((String_140035890*)this,(const View_140111C30*)&other);
 value=other.value;flag=other.flag;handle=other.handle;if(handle)_InterlockedExchangeAdd(&handle->refs,1);
 }
};
inline void* operator new(unsigned __int64,void* p)noexcept{return p;}
// 0x0000000140835860
void sub_0000000140835860(void*,Entry_140835860* first,Entry_140835860* last,Entry_140835860* dest){
 for(;first!=last;++first,++dest)new(dest)Entry_140835860(*first);
 sub_00000001405B6F60((Object_1405B6F60*)dest,(Object_1405B6F60*)dest);
}
