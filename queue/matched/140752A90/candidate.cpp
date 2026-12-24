void* sub_0000000140752F30(unsigned long long); // 0x0000000140752F30
void sub_0000000140752EC0(void*,unsigned long long); // 0x0000000140752EC0
#include <string>
#include <cstring>
template<class T> struct EngineAllocator_140752A90 {
 using value_type=T;
 EngineAllocator_140752A90() noexcept=default;
 template<class U> EngineAllocator_140752A90(const EngineAllocator_140752A90<U>&) noexcept {}
 T* allocate(unsigned long long n) {return (T*)sub_0000000140752F30(n*sizeof(T));}
 void deallocate(T* p,unsigned long long n) {sub_0000000140752EC0(p,n*sizeof(T));}
};
// non-original: the target calls the canonical memcpy runtime for both trait operations.
struct Traits_140752A90 : std::char_traits<char> {
 static char* move(char* d,const char* p,unsigned long long n) {return (char*)memcpy(d,p,n);}
};
namespace std {
 void _Xlength_error(const char*); // 0x00000001414B8D88
 void _Xlen_string(); // 0x0000000140751570
}
using String_140752A90=std::basic_string<char,Traits_140752A90,EngineAllocator_140752A90<char>>;
// 0x0000000140752A90
String_140752A90* sub_0000000140752A90(String_140752A90* pThis,const char* pData,unsigned long long nSize) {return &pThis->assign(pData,nSize);}
