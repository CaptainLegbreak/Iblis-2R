struct State_BC9CC0{unsigned int value:24;unsigned int phase:2;unsigned int reserved:2;unsigned int remaining:2;unsigned int high:2;};
// Inferred incremental UTF-8 byte encoder. Two-bit remaining/phase counters and24-bit scalar field are observed; invalid Unicode scalar/noncharacter checks precede any new-state publication. Identity is unresolved (pinned MSVC headers do not contain this helper).
// 0x0000000140BC9CC0
int sub_0000000140BC9CC0(unsigned int code,char*out,State_BC9CC0*state){auto&current=*state;if(!current.phase){if(code<0x80){*out=(char)code;return 0;}if(code>=0x110000)return 3;if(code<0x10000&&((unsigned short)code&0xf800)==0xd800)return 3;if((code&0xfffe)==0xfffe)return 3;if(code-0xfdd0<=0x1f)return 3;current.value=code;current.phase=1;unsigned int remaining;if(code<0x800)remaining=1;else remaining=code<0x10000?2:3;current.remaining=remaining;switch(current.remaining){case 1:*out=(char)((current.value>>6)|0xc0);return 2;case 2:*out=(char)((current.value>>12)|0xe0);return 2;case 3:*out=(char)((current.value>>18)|0xf0);return 2;default:break;}}
--current.remaining;if(current.remaining){++current.phase;*out=(char)(((current.value>>(6*current.remaining))&0x3f)|0x80);return 2;}current.phase=0;*out=(char)((current.value&0x3f)|0x80);return 0;}




