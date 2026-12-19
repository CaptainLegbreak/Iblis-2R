extern "C" __declspec(dllimport) int __stdcall GetThreadPriority(void*);
// non-original: inferred engine priority mapping; Windows priority error/enum identifies import.
// 0x1407FE1C0
int sub_00000001407FE1C0(void*thread){int p=GetThreadPriority(thread);if(p==0x7fffffff)return 2;switch(p){case -15:case -2:return 0;case -1:return 1;case 0:case 1:return 2;case 2:return 3;case 15:return 4;default:return 2;}}
