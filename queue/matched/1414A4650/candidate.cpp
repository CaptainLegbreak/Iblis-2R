// Reserves room for at least nCapacity characters in an engine-allocated string; a request below the current
// capacity only shrinks a heap buffer back into the small buffer when the text fits.
extern "C" void* memcpy(void*,const void*,unsigned long long);
void* sub_0000000140752F30(unsigned long long); // 0x0000000140752F30
void sub_0000000140752EC0(void*,unsigned long long); // 0x0000000140752EC0
#include <string>
template<class T> struct EngineAllocator_1414A4650 {
 using value_type=T;
 EngineAllocator_1414A4650() noexcept=default;
 template<class U> EngineAllocator_1414A4650(const EngineAllocator_1414A4650<U>&) noexcept {}
 T* allocate(unsigned long long n) {return (T*)sub_0000000140752F30(n*sizeof(T));}
 void deallocate(T* p,unsigned long long n) {sub_0000000140752EC0(p,n*sizeof(T));}
};
// non-original: the target calls the canonical memcpy runtime for the trait copies.
struct Traits_1414A4650 : std::char_traits<char> {
 static char* copy(char* d,const char* p,unsigned long long n) {return (char*)memcpy(d,p,n);}
 static char* move(char* d,const char* p,unsigned long long n) {return (char*)memcpy(d,p,n);}
};
namespace std {
 void _Xlength_error(const char*); // 0x00000001414B8D88
 void _Xlen_string(); // 0x0000000140751570
}
using String_1414A4650=std::basic_string<char,Traits_1414A4650,EngineAllocator_1414A4650<char>>;
// 0x00000001414A4650
void sub_00000001414A4650(String_1414A4650* pThis,unsigned long long nCapacity) {pThis->reserve(nCapacity);}
