// non-original: separate sign predicates retain the full lexical comparison result before equality.
#include <wchar.h>
#pragma intrinsic(wmemcmp)
struct String_140A2CC70{unsigned short*p;unsigned long long n;};struct Node_140A2CC70{Node_140A2CC70*next;String_140A2CC70 key;};
inline int KeyCompare_140A2CC70(const String_140A2CC70&a,const String_140A2CC70&b){auto n=a.n<b.n?a.n:b.n;if(n){int r=wmemcmp(reinterpret_cast<const wchar_t*>(b.p),reinterpret_cast<const wchar_t*>(a.p),n);if(r)return r;}return static_cast<int>(b.n)-static_cast<int>(a.n);}
// 0x0000000140A2CC70
Node_140A2CC70* sub_0000000140A2CC70(void*,Node_140A2CC70*head,const String_140A2CC70*key){auto previous=head;for(auto p=head->next;p;p=p->next){int result=KeyCompare_140A2CC70(p->key,*key);if(!(result<0||result>0))break;previous=p;}return previous;}
