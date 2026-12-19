extern "C" __declspec(dllimport) unsigned long long __stdcall socket(int,int,int);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
struct Network_1407C0350{char prefix[0x18];char lock[0x28];char sockets[1];};
extern Network_1407C0350* g_0000000141DEA290; // 0x0000000141DEA290
struct InsertResult{void* node;bool inserted;};
void sub_0000000140820FB0(void*,InsertResult*,const unsigned long long*); // 0x0000000140820FB0
struct Policy{char gap[0x10];unsigned type;};
// Inferred tracked socket factory, AF_INET/INET6/UNIX and datagram/stream mapping; exact original wrapper identity unknown.
// 0x000000014081D340
unsigned long long sub_000000014081D340(const Policy* self,int family){unsigned type=self->type;int af;switch(family){case 1:af=2;break;case 2:af=23;break;case 3:af=1;break;default:af=2;break;}auto result=socket(af,1+(type==1),0);if(static_cast<long long>(result)<0){WSAGetLastError();return result;}auto registry=g_0000000141DEA290;auto value=result;InsertResult inserted;EnterCriticalSection(registry->lock);sub_0000000140820FB0(registry->sockets,&inserted,&value);LeaveCriticalSection(registry->lock);return result;}




