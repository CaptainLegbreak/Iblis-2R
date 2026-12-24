struct Value{char bytes[180];};
// non-original: ordinary one-element copy-and-advance boundary preserves observed typed-copy semantics.
inline Value* CopyOne(Value*dest,const Value*source){*dest=*source;return dest+1;}
// 0x00000001407C8880
Value* sub_00000001407C8880(const Value*first,const Value*last,Value*out){ Value* l_out = out;for(;first!=last;++first)l_out=CopyOne(l_out,first);return l_out;}


