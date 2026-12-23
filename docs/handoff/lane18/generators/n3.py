from atom import w,W
import itertools,re
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='1410EBC90'; s=open(f'{W}{v}/b1.cpp').read()
G=f'''    {{
        Lock_{v} tGuard(tLock);
        pTables->tFirst.Clear();
        pTables->tSecond.Clear();
    }}
'''
BD={'g':G,
'e':G.replace(f'Lock_{v} tGuard(tLock);','EnterCriticalSection(&tLock);').replace('tSecond.Clear();','tSecond.Clear();\n        LeaveCriticalSection(&tLock);'),
'k':G.replace('        pTables->tFirst',f'        Tables_{v}* pKept = pTables;\n        pKept->tFirst').replace('pTables->tSecond','pKept->tSecond'),
'ek':G.replace(f'Lock_{v} tGuard(tLock);',f'EnterCriticalSection(&tLock);\n        Tables_{v}* pKept = pTables;').replace('pTables->t','pKept->t').replace('tSecond.Clear();','tSecond.Clear();\n        LeaveCriticalSection(&tLock);')}
CL=s[s.index('    __forceinline void Clear()'):s.index('template <class Node>')] if 0 else None
i=s.index('            for (unsigned long long i = 0;'); j=s.index('        nSize = 0;',i); LOOP=s[i:j]
LS={'0':LOOP,
'1':LOOP.replace('Node* pNode = ppBuckets[i];\n                while (pNode)\n                {','for (Node* pNode = ppBuckets[i]; pNode;)\n                {'),
'2':LOOP.replace('Node* pNode = ppBuckets[i];\n                while (pNode)\n','Node* pNext;\n                for (Node* pNode = ppBuckets[i]; pNode; pNode = pNext)\n').replace('Node* pNext = pNode->pNext;','pNext = pNode->pNext;').replace('                    pNode = pNext;\n',''),
'3':LOOP.replace('pNode->~Node();\n                    sub_0000000140BB4BD0()->Free(pNode);','Release(pNode);')}
n=0;M=[]
for (a,g),(b,l),cu in itertools.product(BD.items(),LS.items(),(0,1)):
    t=rep(rep(s,G,g),LOOP,l)
    if b=='3': t=t.replace('    __forceinline void Clear()','''    static __forceinline void Release(Node* pNode)
    {
        pNode->~Node();
        sub_0000000140BB4BD0()->Free(pNode);
    }
    __forceinline void Clear()''',1)
    if cu:
        if ' ~MessageBase1' not in t: raise 1
        # node destroyed through its pair member
        t=t.replace(f'    Message1_{v} tKey;                // 0x08\n    Value_{v} tValue;                 // 0x28',f'    struct Pair {{ Message1_{v} tKey; Value_{v} tValue; }} tPair;   // 0x08').replace('pNode->~Node();','DestroyNode(pNode);')
        t=t.replace('template <class Node>\nstruct Map_','template <class Node>\n__forceinline void DestroyNode(Node* pNode)\n{\n    pNode->~Node();\n}\n\ntemplate <class Node>\nstruct Map_',1)
    w(v,f'c{n:02d}',t); M.append((a,b,cu)); n+=1
print(list(enumerate(M))[:3])
