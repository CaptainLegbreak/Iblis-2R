struct Result_140A60A00{unsigned char status,domain;int code;Result_140A60A00(unsigned char s,int c):status(s),domain(4),code(c){}};struct Owner_140A60A00{char pad[0xe0];void*device;};
extern const unsigned char g_000000014176A8F0[]; // 0x14176A8F0
using Callback_140A60A00=int(*)(void*,unsigned,const void*,void**);
struct Context_140A60A00{Result_140A60A00 sub_0000000140A60A00(Callback_140A60A00,void*,Owner_140A60A00*,unsigned,void**);};
// non-original: inferred non-POD HRESULT value result and member callback wrapper matches hidden result ABI.
// 0x140A60A00
Result_140A60A00 Context_140A60A00::sub_0000000140A60A00(Callback_140A60A00 callback,void*,Owner_140A60A00*owner,unsigned flags,void**object){int result=callback(owner->device,flags,g_000000014176A8F0,object);switch(result){case 0:return Result_140A60A00(0,result);case (int)0x8007000e:return Result_140A60A00(2,result);case (int)0x887a0001:case (int)0x887a0005:case (int)0x887a0006:case (int)0x887a0007:case (int)0x887a0020:return Result_140A60A00(3,result);default:return Result_140A60A00(1,result);}}
