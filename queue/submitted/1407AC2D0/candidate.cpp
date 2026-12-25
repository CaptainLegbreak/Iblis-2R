
struct CRITICAL_SECTION{char aData[0x28];};
extern "C" __declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION*);
// Inferred Winsock close: socket handle, network registry, and slot in the same import region as setsockopt.
extern "C" __declspec(dllimport) int closesocket(unsigned long long);
struct RBNode_1407AFBB0{void* p0;RBNode_1407AFBB0* pLeft;RBNode_1407AFBB0* pRight;void* p18;long long nSocket;};
struct RBTree_1407AF620{RBNode_1407AFBB0* pRoot;};
struct Network_14074FB60{char unknown0[0x10];void* pClient;CRITICAL_SECTION lock;RBTree_1407AF620 sockets;};
extern Network_14074FB60* g_0000000141CFB088; // 0x0000000141CFB088
RBNode_1407AFBB0* sub_00000001407AF620(RBTree_1407AF620* pTree, RBNode_1407AFBB0* pZ);   // 0x00000001407AF620
struct Object_1407AC2D0{char unknown0[0x299];bool bSkipClose;};
// 0x00000001407AC2D0
void sub_00000001407AC2D0(Object_1407AC2D0* p,long long socket){if(p->bSkipClose){p->bSkipClose=false;return;}closesocket(socket);if(g_0000000141CFB088&&socket>=0){auto lock=&g_0000000141CFB088->lock;EnterCriticalSection(lock);auto tree=&g_0000000141CFB088->sockets;auto candidate=reinterpret_cast<RBNode_1407AFBB0*>(tree);auto node=tree->pRoot;while(node){if(node->nSocket>=socket){candidate=node;node=node->pLeft;}else node=node->pRight;}if(candidate!=reinterpret_cast<RBNode_1407AFBB0*>(tree)&&socket>=candidate->nSocket)sub_00000001407AF620(tree, candidate);LeaveCriticalSection(lock);}}
