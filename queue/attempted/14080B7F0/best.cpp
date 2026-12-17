struct Writer_140817440;void sub_0000000140817440(const char*,Writer_140817440*); // 0x0000000140817440
extern unsigned g_0000000141D38140; // 0x0000000141D38140
struct Row{const char*text;unsigned char key;};struct Rows{Row*data;unsigned count;};struct Self{void*gap;Writer_140817440*writer;};
inline bool Equal(const unsigned char*a,const unsigned char*b,unsigned n){for(unsigned i=0;i<n;++i)if(a[i]!=b[i])return false;return true;}
// Non-original generic byte-range equality and row names for observed one-byte key.
// 0x000000014080B7F0
bool sub_000000014080B7F0(Self*self,const unsigned char*key,const Rows*rows){auto count=rows->count;auto data=rows->data;for(unsigned i=0;i<count;++i){if(Equal(key,&data[i].key,1)){if(i==g_0000000141D38140)return false;sub_0000000140817440(data[i].text,self->writer);return true;}}return false;}
