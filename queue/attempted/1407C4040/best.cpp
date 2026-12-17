#include <utility>
#include <algorithm>
#include <string.h>
using U64=unsigned long long;
struct TreeNode_1400B0EC0{TreeNode_1400B0EC0*pParent,*pLeft,*pRight;char bIsNil;};
TreeNode_1400B0EC0*sub_00000001400B0EC0(TreeNode_1400B0EC0*); // 0x00000001400B0EC0
struct Slice_7C4040{const char*data;U64 size;};struct Node_7C4040;using Position_7C4040=std::pair<Node_7C4040*,Node_7C4040**>;struct Node_7C4040{Node_7C4040*parent,*left,*right;char nil;Slice_7C4040 key;Position_7C4040 sub_00000001407C4040(const Slice_7C4040&);};
static inline const U64& Min_7C4040(const U64&a,const U64&b){return a<b?a:b;}
static inline int Compare_7C4040(const char*a,U64 na,const char*b,U64 nb){U64 n=(std::min)(na,nb);int result=0;if(n)result=memcmp(a,b,n);if(!result)result=static_cast<int>(static_cast<unsigned>(na)-static_cast<unsigned>(nb));return result;}
// non-original observed tree/key/position views. Defined unsigned subtraction preserves retail32-bit length-difference bits.
// 0x00000001407C4040
Position_7C4040 Node_7C4040::sub_00000001407C4040(const Slice_7C4040&search){auto node=parent;auto previous=this;bool isLeft=true;if(node){auto size=search.size;auto data=search.data;do{previous=node;isLeft=Compare_7C4040(data,size,node->key.data,node->key.size)<0;node=isLeft?node->left:node->right;}while(node);if(!isLeft){if(Compare_7C4040(previous->key.data,previous->key.size,data,size)<0)return {previous,&previous->right};return {previous,nullptr};}}if(previous==left)return {previous,&previous->left};auto prior=reinterpret_cast<Node_7C4040*>(sub_00000001400B0EC0(reinterpret_cast<TreeNode_1400B0EC0*>(previous)));if(Compare_7C4040(prior->key.data,prior->key.size,search.data,search.size)<0)return {previous,&previous->left};return {prior,nullptr};}
