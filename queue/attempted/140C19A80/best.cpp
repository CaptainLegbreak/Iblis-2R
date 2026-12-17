
extern "C" int memcmp(const void*,const void*,unsigned long long);
struct Key{unsigned kind,pad;const char*data;unsigned long long size;};struct Entry{Key key,value;};
// Non-original direct find control flow and selected readonly key-kind loads preserve actual per-candidate memory comparisons.
// 0x0000000140C19A80
Entry* sub_0000000140C19A80(Entry*first,Entry*last,const Key&key){for(;first!=last;++first){auto kind=first->key.kind;if(kind-3u<=2u){if(kind==*reinterpret_cast<volatile const unsigned*>(&key.kind))break;}else if(kind==*reinterpret_cast<volatile const unsigned*>(&key.kind)){auto bn=key.size;auto an=first->key.size;auto n=bn>=an?an:bn;if(!n||!memcmp(first->key.data,key.data,n)){if(static_cast<unsigned>(an)==static_cast<unsigned>(bn))break;}}}return first;}


