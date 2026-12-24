// non-original: separate sign predicates retain the full lexical comparison result before equality.
#include <wchar.h>
#pragma intrinsic(wmemcmp)
struct String_1409BA060{unsigned short*p;unsigned long long n;};struct Node_1409BA060{Node_1409BA060*next;String_1409BA060 key;};
inline int KeyCompare_1409BA060(const String_1409BA060&a,const String_1409BA060&b){auto n=a.n<b.n?a.n:b.n;if(n){int r=wmemcmp(reinterpret_cast<const wchar_t*>(b.p),reinterpret_cast<const wchar_t*>(a.p),n);if(r)return r;}return static_cast<int>(b.n)-static_cast<int>(a.n);}
// 0x00000001409BA060
Node_1409BA060* sub_00000001409BA060(void*,Node_1409BA060*head,const String_1409BA060*key){auto previous=head;for(auto p=head->next;p;p=p->next){int result=KeyCompare_1409BA060(p->key,*key);if(!(result<0||result>0))break;previous=p;}return previous;}
