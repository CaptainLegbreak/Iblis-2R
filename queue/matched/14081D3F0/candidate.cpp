
struct CRITICAL_SECTION{char aData[0x28];};
extern "C" __declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION*);
// Inferred Winsock close: socket handle, network registry, and slot in the same import region as setsockopt.
extern "C" __declspec(dllimport) int closesocket(unsigned long long);
struct RBNode_140820CD0{void* p0;RBNode_140820CD0* pLeft;RBNode_140820CD0* pRight;void* p18;long long nSocket;};
struct RBTree_140820740{RBNode_140820CD0* pRoot;};
struct Network_1407C0350{char unknown0[0x10];void* pClient;CRITICAL_SECTION lock;RBTree_140820740 sockets;};
extern Network_1407C0350* g_0000000141DEA290; // 0x0000000141DEA290
RBNode_140820CD0* sub_0000000140820740(RBTree_140820740* pTree, RBNode_140820CD0* pZ);   // 0x0000000140820740
struct Object_14081D3F0{char unknown0[0x299];bool bSkipClose;};
// 0x000000014081D3F0
void sub_000000014081D3F0(Object_14081D3F0* p,long long socket){if(p->bSkipClose){p->bSkipClose=false;return;}closesocket(socket);if(g_0000000141DEA290&&socket>=0){auto lock=&g_0000000141DEA290->lock;EnterCriticalSection(lock);auto tree=&g_0000000141DEA290->sockets;auto candidate=reinterpret_cast<RBNode_140820CD0*>(tree);auto node=tree->pRoot;while(node){if(node->nSocket>=socket){candidate=node;node=node->pLeft;}else node=node->pRight;}if(candidate!=reinterpret_cast<RBNode_140820CD0*>(tree)&&socket>=candidate->nSocket)sub_0000000140820740(tree, candidate);LeaveCriticalSection(lock);}}
