#include <intrin.h>
struct String_1400357E0;
struct View_1400F2880;
struct Object_140548490;
String_1400357E0* sub_00000001400F2880(String_1400357E0*,const View_1400F2880*); // 0x00000001400F2880
void sub_0000000140548490(Object_140548490*,Object_140548490*); // 0x0000000140548490
struct Handle_1407C46A0 {char unknown[0xC4];volatile long refs;};
// non-original: observed aggregate copy constructor, including shared-handle ownership.
struct Entry_1407C46A0 {
 char text[0xB8];int value;unsigned char flag;char gap[3];Handle_1407C46A0* handle;
 Entry_1407C46A0(const Entry_1407C46A0& other){
 sub_00000001400F2880((String_1400357E0*)this,(const View_1400F2880*)&other);
 value=other.value;flag=other.flag;handle=other.handle;if(handle)_InterlockedExchangeAdd(&handle->refs,1);
 }
};
inline void* operator new(unsigned __int64,void* p)noexcept{return p;}
// 0x00000001407C46A0
void sub_00000001407C46A0(void*,Entry_1407C46A0* first,Entry_1407C46A0* last,Entry_1407C46A0* dest){
 for(;first!=last;++first,++dest)new(dest)Entry_1407C46A0(*first);
 sub_0000000140548490((Object_140548490*)dest,(Object_140548490*)dest);
}
