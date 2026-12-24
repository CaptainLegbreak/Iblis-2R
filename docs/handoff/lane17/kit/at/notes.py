"""notes.py FILE: add the differs notes and verified names"""
import re,sys
p=sys.argv[1]; s=re.sub(r'\|\\\n\s*\|','||',open(p).read())
N='// iblis: differs the same object under the type this unit uses\n'
for v in '140067390 14028D240 1400DD5D0'.split():
    s=re.sub(r'(?m)^(?=\S)([^\n/]*\bsub_0*%s\([^\n]*\);[^\n]*\n)(?!// iblis)'%v,lambda m:m[1]+N,s)
s=re.sub(r'(?m)^(?=\S)([^\n/]*\bsub_0*14032E850\([^\n]*\);[^\n]*\n)(?!// iblis)',lambda m:m[1]+'// iblis: differs the second argument is loaded as a byte here, which an int parameter does not give\n',s)
s=s.replace('int sub_0000000140255AB0(','unsigned int sub_0000000140255AB0(').replace('unsigned unsigned','unsigned').replace('nOwnerGuid;                         // 0x12C','dwOwnerGUID;                        // 0x12C').replace('pUnit->nOwnerGuid','pUnit->dwOwnerGUID')
open(p,'w').write(s)
s=open(p).read()
s=re.sub(r'\bownerType\b','nOwnerType',s); s=re.sub(r'\bownerId\b','nOwnerId',s)
s=s.replace('sub_000000014040F150','CanApply').replace('sub_0000000140238EB0','Animation').replace('const void* szFile','const char* szFile')
for v in ['sub_00000001404101E0','sub_000000014041B750','sub_000000014040F0C0','sub_0000000140255720','sub_000000014037DF00','sub_000000014040F240','ApplyState','sub_00000001403F5EB0','sub_000000014020BB00','sub_0000000140361D30']:
    s=re.sub(r'(?m)^(?=\S)([^\n/]*\b%s\([^\n]*\);[^\n]*\n)(?!// iblis|// The ver)'%v,lambda m:m[1]+N,s)
open(p,'w').write(s)
s=open(p).read()
for v in ['Spawn','sub_0000000140368F00','sub_00000001403690A0','sub_0000000140412DF0']:
    s=re.sub(r'(?m)^(?=\S)(?!static|inline)([^\n/]*\b%s\([^\n]*\);[^\n]*\n)(?!// iblis|// The ver)'%v,lambda m:m[1]+N,s)
i=s.find('struct SpawnArgs_1403E4640\n')
if i>=0:
    j=s.index('};\n',i); b=s[i:j]
    b=b.replace('nClassId;','n18;     ').replace('nMode;','n1C;  ').replace('nFlags;','n30;   ')
    s=s[:i]+b+s[j:]
    s=s.replace('tArgs.nClassId','tArgs.n18').replace('tArgs.nMode =','tArgs.n1C =').replace('tArgs.nFlags','tArgs.n30')
s=re.sub(r'\bpStatList;( *)// 0x088',r'stats;\1    // 0x088',s).replace('pUnit->pStatList','pUnit->stats')
s=re.sub(r'(?m)^(void sub_000000014035F140\([^\n]*\);[^\n]*\n)(?!// iblis)',lambda m:m[1]+N,s)
open(p,'w').write(s)
