struct Record_140F19180;struct Table_140F19180{unsigned*p;unsigned n;void Expand(const Record_140F19180*,unsigned short*,unsigned)const;};struct Record_140F19180{unsigned pad;unsigned short offset;unsigned short pad6;};
inline unsigned short Offset_140F19180(const Record_140F19180*p){return p->offset;}
inline void ExpandRow_140F19180(const Table_140F19180*t,unsigned short base,unsigned n,unsigned short*out){if(n){unsigned long long index=0;auto write=out;long long remaining=n;do{*write++=static_cast<unsigned short>(base+t->p[index++]);}while(--remaining);}}
// 0x0000000140F19180
void Table_140F19180::Expand(const Record_140F19180*rows,unsigned short*out,unsigned count)const{auto t=this;unsigned n=t->n;auto end=out+static_cast<unsigned>(n*count);for(;out<end;out+=n){unsigned short base=Offset_140F19180(rows);++rows;ExpandRow_140F19180(t,base,n,out);}}
