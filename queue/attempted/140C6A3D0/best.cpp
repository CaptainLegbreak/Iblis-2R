#include <cstring>
struct Key{unsigned kind;unsigned pad;const char* data;unsigned long long size;};
struct Node{Node* parent;Node* left;Node* right;unsigned long long unknown;Key key;};
inline bool Less(const Key& a,const Key& b,unsigned kind){bool less=a.kind<kind;if(a.kind==kind&&a.kind!=3&&a.kind!=4){auto nb=b.size;auto na=a.size;auto n=nb>=na?na:nb;int diff=0;if(n)diff=std::memcmp(a.data,b.data,n);if(!diff)diff=static_cast<int>(na)-static_cast<int>(nb);less=diff<0;}return less;}
// Inferred custom-key tree lower bound, first context argument unused in observed specialization.
// 0x0000000140C6A3D0
Node* sub_0000000140C6A3D0(void*,Node* node,Node* result,const Key* key){unsigned kind=key->kind;while(node){if(!Less(node->key,*key,kind)){result=node;node=node->left;}else node=node->right;}return result;}



