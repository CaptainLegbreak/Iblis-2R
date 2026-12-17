#include <cstdint>
#include <new>
extern void** g_0000000141D0CEA0; // 0x0000000141D0CEA0
using Allocate=void*(*)(void*,unsigned long long,unsigned long long);
struct Child{char bytes[0x128];Child(const Child&); // 0x000000014097B540
};

struct Element{unsigned long long word;Child child;Element(const Element& s):word(s.word),child(s.child){}};
struct Object{Element* data;long long count;unsigned long long capacity:63;unsigned long long notOwned:1;bool enabled;char gap19[7];unsigned kind;Object(const Object&);};
// non-original: byte cursor follows the real nested child member at+8, enclosing record reconstructed with its proven member offset.
// Inferred actual copied array/options object: writes through kind+20 establish minimum aligned extent28. No48B cookie-derived padding.
// 0x00000001409B3690
Object::Object(const Object& s){data=nullptr;count=0;capacity=0;notOwned=0;auto first=s.data;auto last=first+s.count;long long n=last-first;unsigned long long bytes=static_cast<unsigned long long>(n)*sizeof(Element);Element* out;if(!bytes)out=nullptr;else out=static_cast<Element*>(((Allocate)g_0000000141D0CEA0[1])(&g_0000000141D0CEA0,bytes,8));data=out;capacity=n;notOwned=0;if(first!=last){auto delta=reinterpret_cast<std::uintptr_t>(out)-reinterpret_cast<std::uintptr_t>(first);auto cursor=reinterpret_cast<std::uintptr_t>(first)+8;do{*reinterpret_cast<unsigned long long*>(cursor+delta-8)=*reinterpret_cast<const unsigned long long*>(cursor-8);new(reinterpret_cast<Child*>(cursor+delta))Child(*reinterpret_cast<const Child*>(cursor));cursor+=sizeof(Element);}while(cursor-8!=reinterpret_cast<std::uintptr_t>(last));}count=n;enabled=s.enabled;kind=s.kind;}




