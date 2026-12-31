"""A unique insert into the game's red-black tree set or map (callers of 0x1400A60F0 and 0x1400A00B0), written from a few names.

gen(va, cut, tree, node, key, argument, key in the argument, allocation, fill, result, signature, ...) replaces everything in
work/<va>/candidate.cpp from the text `cut` on and tries the variants with contrib/vary.py. The shape is 0x1412B3F50's: FindLink
returns the link the key hangs on and gives the parent and the node found in two outputs; InsertAt makes the node. result is
'pair' for {node, bool} or an expression with $ for the node, like '&$->tValue'. Example at the end of the file.
"""
import re,os,subprocess
def gen(va,cut,T,N,K,argdecl,argkey,alloc,fill,ret,sig,nkey='nKey',names=('pRoot','pLeftmost','pRightmost','nCount'),less='a < b',base=None,pre='',end=None,klist='{{&|| }}'):
    root,lm,rm,cnt=names
    s=open('work/%s/candidate.cpp'%va).read() if base is None else base
    s=s[:s.index(cut)]
    t=pre+'''typedef %s Tree; typedef %s Node; typedef %s Key;
inline bool Less(const Key& a, const Key& b) { return %s; }
__forceinline Node** FindLink(Tree* pTree, const Key%s tKey, Node*& pParentOut, Node*& pFound)
{
    Node* pParent = (Node*)pTree;
    Node* pAt = pTree->ROOT;
    bool bLess = true;
    while (pAt)
    {
        pParent = pAt;
        bLess = Less(tKey, pAt->NKEY);
        pAt = bLess ? pAt->pLeft : pAt->pRight;
    }
    pParentOut = pParent;
    if (bLess)
    {
        if (pParent == pTree->LM)
        {
            pFound = pParent;
            return &pParent->pLeft;
        }
        Node* const pBefore = (Node*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (Less(pBefore->NKEY, tKey))
        {
            pFound = pParent;
            return &pParent->pLeft;
        }
        pFound = pBefore;
        return nullptr;
    }
    if (Less(pParent->NKEY, tKey))
    {
        pFound = pParent;
        return &pParent->pRight;
    }
    pFound = pParent;
    return nullptr;
}
__forceinline Node* InsertAt(Tree* pTree, Node** ppLink, Node* pParent, ARGDECL)
{
        ALLOC
        FILL
        ++pTree->CNT;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (Node*)pTree)
        {
            pTree->ROOT = pNew;
            pTree->LM = pNew;
            pTree->RM = pNew;
        }
        else
        {
            *ppLink = pNew;
            if (pParent == pTree->LM and ppLink == &pParent->pLeft)
                pTree->LM = pNew;
            if (pParent == pTree->RM and ppLink == &pParent->pRight)
                pTree->RM = pNew;
        }
        sub_00000001400A60F0((RBNode_1400A60F0**)pTree, (RBNode_1400A60F0*)pNew);
        return pNew;
}
XEMPL// 0x%s
SIG
{
    {{Node* pParent; Node* pFound;||Node* pFound; Node* pParent;}}
    Node** const ppLink = FindLink(TREE, ARGKEY, pParent, pFound);
    RET
}
'''%(T,N,K,less,klist,va.rjust(16,'0'))
    an=argdecl.split()[-1].lstrip('&')
    tree='this' if '::' in sig else 'pMap'
    t=t.replace('XEMPL','' if ret=='pair' else '''struct R { Node* pNode; bool b; }; struct It { Node* pNode; It(Node* p) : pNode(p) {} It(const R& r) : pNode(r.pNode) {} };
{{__forceinline||inline}} R Emplace(Tree* pTree, Node** ppLink, Node* pParent, Node* pFound, ARGDECL) { if (not ppLink) return R{pFound, false}; return R{InsertAt(pTree, ppLink, pParent, AN), true}; }
''')
    if ret=='pair':
        R='R r; if (not ppLink) { r.pNode = pFound; r.bInserted = false; return r; } r.pNode = InsertAt(TREE, ppLink, pParent, AN); r.bInserted = true; return r;'
        R='{{'+R+'||R r; if (ppLink) { r.pNode = InsertAt(TREE, ppLink, pParent, AN); r.bInserted = true; return r; } r.pNode = pFound; r.bInserted = false; return r;||if (ppLink) return {InsertAt(TREE, ppLink, pParent, AN), true}; return {pFound, false};||if (not ppLink) return {pFound, false}; return {InsertAt(TREE, ppLink, pParent, AN), true}; }}'
        R=re.sub(r'\bR r;',sig.split()[0]+' r;',R)
    else:
        R='{{Node* const p = ppLink ? InsertAt(TREE, ppLink, pParent, AN) : pFound; return VAL;||Node* p = pFound; if (ppLink) p = InsertAt(TREE, ppLink, pParent, AN); return VAL;||Node* p; if (ppLink) p = InsertAt(TREE, ppLink, pParent, AN); else p = pFound; return VAL;||if (ppLink) pFound = InsertAt(TREE, ppLink, pParent, AN); return VALF;||if (not ppLink) return VALF; return VALG;||if (ppLink) return VALG; return VALF;||if (not ppLink) return VALF; Node* const p = InsertAt(TREE, ppLink, pParent, AN); return VAL;||const R r = Emplace(TREE, ppLink, pParent, pFound, AN); return VALR;||R r; r.pNode = pFound; r.b = false; if (ppLink) { r.pNode = InsertAt(TREE, ppLink, pParent, AN); r.b = true; } return VALR;||const It it = Emplace(TREE, ppLink, pParent, pFound, AN); return VALI;||const It it = {Emplace(TREE, ppLink, pParent, pFound, AN).pNode}; return VALI;}}'.replace('VALR',ret.replace('$','r.pNode')).replace('VALI',ret.replace('$','it.pNode')).replace('VALG',ret.replace('$','InsertAt(TREE, ppLink, pParent, AN)')).replace('VALF',ret.replace('$','pFound')).replace('VAL',ret.replace('$','p'))
    for a,b in (('RET',R),('TREE',tree),('ARGDECL',argdecl),('ARGKEY',argkey),('ALLOC',alloc),('FILL',fill),('SIG',sig),('NKEY',nkey),('ROOT',root),('LM',lm),('RM',rm),('CNT',cnt)): t=re.sub(r'\b%s\b'%a,lambda m:b,t)
    t=re.sub(r'\bAN\b',an,t)
    s=s+t
    s=s.replace('\n','\n#include <iso646.h>\n',1) if s.startswith('// iblis') else '#include <iso646.h>\n'+s
    open('work/%s/template.cpp'%va,'w').write(s)
    print(va,subprocess.run(['python3','contrib/vary.py',va,'work/%s/template.cpp'%va,'900'],capture_output=True,text=True).stdout)

if __name__=='__main__':
    # 0x140C98990, a set of bytes:
    gen('140C98990','@@','Set_140C98990','SetNode_140C98990','unsigned char','const unsigned char& nKey','nKey',
        'Node* pNew = (Node*)sub_0000000140B3AC60()->Allocate(sizeof(Node), 0x10);','pNew->nKey = nKey;','pair',
        'InsertResult_140C98990 Set_140C98990::Insert(const unsigned char& nKey)')
