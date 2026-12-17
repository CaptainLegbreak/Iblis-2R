#pragma pack(push,1)
struct Input{unsigned char flags;unsigned id;};
#pragma pack(pop)
struct Result{long long handle;unsigned mode,extra;bool flag;};
struct FormatInfo{char prefix[12];unsigned kind;unsigned unused;unsigned size;char tail[8];};
extern const FormatInfo g_000000014165B130[]; // 0x000000014165B130
extern int g_0000000141D38140; // 0x0000000141D38140
// 0x0000000140F18420
int sub_0000000140F18420(const Input* input,Result* output){unsigned mode=(input->flags>>1)&3;unsigned flags=(input->flags>>3)&3;long long id=input->id==static_cast<unsigned>(g_0000000141D38140)?-1ll:input->id;Result result;result.handle=id;result.mode=mode;result.extra=0;result.flag=(flags&1)!=0;if(flags&2){auto index=id==-1?1:((id>>24)&63);auto& info=g_000000014165B130[index];result.extra=info.size;if(info.kind==1)result.extra*=4;}*output=result;return 5;}
