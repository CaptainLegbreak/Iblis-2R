#include <algorithm>
#include <cstring>
struct Key{unsigned kind;unsigned gap;const void* data;unsigned long long size;bool operator<(const Key&)const;};
struct Node;struct Iterator{Node* p;Iterator(Node* n):p(n){}Iterator(const Iterator& s):p(s.p){}};
struct Node{Node* root;char gap8[0x18];Key key;Iterator Find(const Key*);};
Node* sub_0000000140BEEF80(Node*,Node*,Node*,const Key*); // 0x0000000140BEEF80
using std::memcmp;
inline int CompareText(const void* pLeft, unsigned long long nLeft, const void* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nLeft;
    if (nRight < nLeft)
        nCompare = nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}
inline bool Key::operator<(const Key& b)const{const Key& a=*this;auto kind=a.kind;bool result=kind<b.kind;if(kind==b.kind&&kind!=3&&kind!=4)result=CompareText(a.data,a.size,b.data,b.size)<0;return result;}
// Inferred ordered variant-key tree lookup; integer length-result view preserves native low32 difference, original variant type identity unknown.
// 0x0000000140BEE6C0
Iterator Node::Find(const Key* key){auto found=sub_0000000140BEEF80(this,root,this,key);if(found!=this&&!(*key<found->key))return Iterator(found);return Iterator(this);}



