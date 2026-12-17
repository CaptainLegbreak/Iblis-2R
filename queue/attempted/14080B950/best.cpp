#include <intrin.h>
struct Writer_140817440;void sub_0000000140817440(const char*,Writer_140817440*); // 0x0000000140817440
extern unsigned g_0000000141D38140; // 0x0000000141D38140
struct Row{const char*text;unsigned char key[8];};struct Rows{Row*data;unsigned count;};struct Self{void*gap;Writer_140817440*writer;};
inline bool Equal(const unsigned char*a,const unsigned char*b,unsigned n){for(unsigned i=0;i<n;++i)if(a[i]!=b[i])return false;return true;}
inline unsigned FindIndex(const unsigned char*key,const Rows*rows){auto count=rows->count;auto data=rows->data;for(unsigned i=0;i<count;++i){_ReadWriteBarrier();if(Equal(key,data[i].key,3))return i;}return g_0000000141D38140;}
// Non-original semantic find-index/default-sentinel boundary.
// 0x014080B950
bool sub_014080B950(Self*self,const unsigned char*key,const Rows*rows){auto data=rows->data;auto i=FindIndex(key,rows);if(i==g_0000000141D38140)return false;sub_0000000140817440(data[i].text,self->writer);return true;}

