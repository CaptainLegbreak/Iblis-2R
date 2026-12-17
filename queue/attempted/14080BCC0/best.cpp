struct Writer_140817440;void sub_0000000140817440(const char*,Writer_140817440*); // 0x0000000140817440
extern unsigned g_0000000141D38140; // 0x0000000141D38140
struct Key{unsigned words[4];bool operator==(const Key&other)const{for(unsigned i=0;i<4;++i)if(words[i]!=other.words[i])return false;return true;}};
struct Row{const char*text;union{Key key;unsigned long long storage[2];};};struct Rows{Row*data;unsigned count;const Row&operator[](unsigned i)const{return data[i];} const unsigned*GetKey(unsigned i)const{unsigned long long wide=i;return reinterpret_cast<const unsigned*>(reinterpret_cast<unsigned long long>(data)+((2*wide+1)+wide)*8);}};struct Self{void*gap;Writer_140817440*writer;};
inline bool Equal(const unsigned*a,const unsigned*b,unsigned n){for(unsigned i=0;i<n;++i)if(a[i]!=b[i])return false;return true;}
// Non-original typed key equality and row-index accessor, actual16B rows.
// 0x000000014080BCC0
bool sub_000000014080BCC0(Self*self,const Key&key,const Rows*rows){auto count=rows->count;for(unsigned i=0;i<count;++i){if(Equal(key.words,rows->GetKey(i),4)){if(i==g_0000000141D38140)return false;sub_0000000140817440((*rows)[i].text,self->writer);return true;}}return false;}






