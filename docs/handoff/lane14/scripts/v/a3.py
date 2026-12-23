import sys,re; sys.path.insert(0,'/home/claude/v'); from al import *
s=open('/home/claude/iblis-2r/queue/attempted/1400E3490/best.cpp').read()
i=s.index('struct Entry_1400E3490'); 
j=s.index('struct _RTL_SRWLOCK'); k=s.index('struct IAllocator_415AEB00')
body=s[i:]
W=HEAD+'\n'+s[j:k]+body.replace('sub_0000000140BB4BD0()->','GetAllocator()->')
TEXTS=[W];LAB=['a']
def A(l,x): TEXTS.append(x);LAB.append(l)
A('off',W.replace('g_0000000141ED238C -= pEntry->nSize + 0x28;','g_0000000141ED238C += -0x28 - pEntry->nSize;'))
