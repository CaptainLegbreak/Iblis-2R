#include <string.h>
using U64=unsigned long long;
struct Key{const char*data;U64 size;};
struct Node_1408E82C0{void*unused;Node_1408E82C0*right,*left;U64 flags;Key key;};
extern Node_1408E82C0* g_0000000141D0CC00; // 0x0000000141D0CC00
inline int Compare(const char*ad,U64 as,const char*bd,U64 bs){U64 size=bs>=as?as:bs;if(size){int result=memcmp(ad,bd,size);if(result)return result;}return (int)as-(int)bs;}
// non-original: selected final size read is qualified to retain the observed second key-size snapshot after tree traversal.
// non-original: physical out-result ABI exposes the observed unused context, result slot and key arguments.
// 0x00000001408E7350
Node_1408E82C0** sub_00000001408E7350(void*,Node_1408E82C0**out,const Key*key){auto sentinel=reinterpret_cast<Node_1408E82C0*>(&g_0000000141D0CC00);auto node=g_0000000141D0CC00;auto found=sentinel;const char* queryData=nullptr;if(node){queryData=key->data;const U64 querySize=key->size;do{if(Compare(node->key.data,node->key.size,queryData,querySize)>=0){found=node;node=node->right;}else node=node->left;}while(node);}if(found!=sentinel){auto foundSize=found->key.size;auto querySize=*static_cast<const volatile U64*>(&key->size);auto size=foundSize>=querySize?querySize:foundSize;int result=0;if(size)result=memcmp(queryData,found->key.data,size);if(!result)result=(int)querySize-(int)foundSize;if(result>=0){*out=found;return out;}}*out=sentinel;return out;}
