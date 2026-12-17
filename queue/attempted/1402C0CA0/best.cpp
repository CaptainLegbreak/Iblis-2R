struct Buffer_14134F860{char* pData;unsigned long long nSize;
// non-original: reconstructed ordinary indexed accessor for the existing byte-buffer prefix.
char& operator[](unsigned long long index){return pData[index];}};
void sub_000000014024D890(Buffer_14134F860*,char*,const char*,const char*); // 0x14024D890
// Direct-callee inspection proves versionCL, expressionRDX, fixed1024B outputR8, contextarg7; slots4/5/6 unused.
// non-original: explicit unused ABI placeholders retain the actual seventh context slot. Normal source setup may require LTCG dropped-argument normalization.
int sub_00000001407D4440(unsigned char,const char*,char*,int,void*,void*,void*); // 0x1407D4440
// 0x1402C0CA0
bool sub_00000001402C0CA0(unsigned char version,const char* expression,char* base,int offset,void*,void*,void*,void* context,Buffer_14134F860* output){char buffer[1024];if(!base)return false;int* destination=reinterpret_cast<int*>(base+offset);int size;if(expression){size=sub_00000001407D4440(version,expression,buffer,0,nullptr,nullptr,context);if(size>0)goto Success;}*destination=-1;return false;Success:int previous=(int)output->nSize;sub_000000014024D890(output,&(*output)[output->nSize],buffer,buffer+size);*destination=previous;return true;}
