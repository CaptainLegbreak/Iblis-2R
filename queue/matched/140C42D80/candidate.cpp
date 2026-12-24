#include <emmintrin.h>
#include <string.h>
using U64=unsigned long long;
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0*,const char*,U64); // 0x000000014005CDB0
struct String_1400357E0{char*pData;U64 nSize,nCapacity;char aBuffer[16];String_1400357E0(const String_1400357E0&source){sub_000000014005CDB0(this,source.pData,source.nSize);}};
struct View_1400F2880{const char*pText;U64 nLength;};
String_1400357E0*sub_00000001400F2880(String_1400357E0*,const View_1400F2880*); // 0x00000001400F2880
struct BigString_CBDF60{char*pData;U64 nSize,nCapacity;char buffer[155];BigString_CBDF60(const BigString_CBDF60&source){sub_00000001400F2880(reinterpret_cast<String_1400357E0*>(this),reinterpret_cast<const View_1400F2880*>(&source));}};
// non-original physical prefix ABI adaptation: verified111C30 writes inline capacity154; source/destination observed subobject extends80..138, matching header24+155char storage rounded8. Its old canonical declaration is a smaller generic prefix view.
struct Vec2_CBDF60{float x,y;};
struct Vec4_CBDF60{float x,y,z,w;};struct Tail_CBDF60{float values[41];};
struct Record_CBDF60{unsigned char f00;unsigned short f02;unsigned f04;unsigned short f08;U64 f10,f18,f20,f28;unsigned short f30,f32;unsigned char f34,f35;Vec4_CBDF60 f38;Vec2_CBDF60 f48;String_1400357E0 f50;unsigned f78;BigString_CBDF60 f80;Tail_CBDF60 f138;unsigned f1dc;unsigned char f1e0,f1e1,f1e2;
Record_CBDF60(const Record_CBDF60&s):f00(s.f00),f02(s.f02),f04(s.f04),f08(s.f08),f10(s.f10),f18(s.f18),f20(s.f20),f28(s.f28),f30(s.f30),f32(s.f32),f34(s.f34),f35(s.f35),f38(s.f38),f48(s.f48),f50(s.f50),f78(s.f78),f80(s.f80),f138(s.f138),f1dc(s.f1dc),f1e0(s.f1e0),f1e1(s.f1e1),f1e2(s.f1e2){}};
#include <new>
static_assert(sizeof(BigString_CBDF60)==0xb8,"observed inline String extent");
// 0x0000000140C42D80
Record_CBDF60*sub_0000000140C42D80(Record_CBDF60*self,const Record_CBDF60*source){return new(self)Record_CBDF60(*source);}
