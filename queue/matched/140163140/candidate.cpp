int sub_00000001401635F0(char*,const char*,...); // 0x1401635F0
struct Child{char prefix[8];const char*name;int Compare(const char*)const;};struct Owner{char prefix[0x58];Child**data;unsigned long long size;};
inline int Child::Compare(const char*right)const{auto left=name;unsigned first=(unsigned char)*left++;unsigned second=(unsigned char)*right++;while(first&&first==second){first=(unsigned char)*left++;second=(unsigned char)*right++;}return (int)first-(int)second;}
// non-original ordinary unsigned-byte string comparison predicate; only the observed NUL-terminated names are read.
// 0x140163140
Child*sub_0000000140163140(Owner*self,int id){char buffer[20];sub_00000001401635F0(buffer,"Tab%d",id);for(auto first=self->data,last=first+self->size;first!=last;++first){auto child=*first;if(child->Compare(buffer)==0)return child;}return nullptr;}
