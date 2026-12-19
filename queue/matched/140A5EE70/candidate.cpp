struct ErrorOptions_140A5EE70 {unsigned char kind,kindHi;unsigned short padding;unsigned code;};
struct sub_0000000140A15620Result {void* pValue;};
struct sub_0000000140A15620Strc {
 void* pUnk0;void* pTarget;
 sub_0000000140A15620Result sub_0000000140A15620(int,void*,ErrorOptions_140A5EE70,void*,...); // 0x0000000140A15620
 // iblis: differs full caller severity 2 occupies R8D, and the packed 8-byte options value is forwarded unchanged through the fifth ABI slot; the verified callee only consumes severity low byte and forwards this value.
};
int sub_00000001400E7CB0(void*,void*,const char*,...); // 0x00000001400E7CB0
// non-original: split the observed low options word into two bytes to preserve its literal store.
// The logger returns through hidden RDX; its severity is observed as full integer 2 in R8D.


// Formats a renderer Aftermath failure and forwards it to the engine logger.
// 0x0000000140A5EE70
void sub_0000000140A5EE70(sub_0000000140A15620Strc* p,unsigned result){char text[1024];switch(result){
 case 0xBAD0000A:sub_00000001400E7CB0(text,(void*)1024,"Aftermath is incompatible with the D3D debug layer.");break;
 case 0xBAD0000C:sub_00000001400E7CB0(text,(void*)1024,"Unsupported driver version - requires at least an NVIDIA R435 display driver.");break;
 case 0xBAD00015:sub_00000001400E7CB0(text,(void*)1024,"Aftermath is incompatible with D3D API interception, such as PIX or Nsight Graphics.");break;
 default:sub_00000001400E7CB0(text,(void*)1024,"Aftermath Error 0x%x",result);break;}
 ErrorOptions_140A5EE70 options;options.kind=1;options.kindHi=0;options.code=0;
 p->sub_0000000140A15620(2,(void*)"pmAftermathError::LogResult",options,text);

}
