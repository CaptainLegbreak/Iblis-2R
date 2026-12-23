"""notes.py FILE: add the differs notes and verified names"""
import re,sys
p=sys.argv[1]; s=re.sub(r'\|\\\n\s*\|','||',open(p).read())
N='// iblis: differs the same object under the type this unit uses\n'
for v in '14006CD90 1402C1610 1400F94C0'.split():
    s=re.sub(r'(?m)^(?=\S)([^\n/]*\bsub_0*%s\([^\n]*\);[^\n]*\n)(?!// iblis)'%v,lambda m:m[1]+N,s)
s=re.sub(r'(?m)^(?=\S)([^\n/]*\bsub_0*140379F40\([^\n]*\);[^\n]*\n)(?!// iblis)',lambda m:m[1]+'// iblis: differs the second argument is loaded as a byte here, which an int parameter does not give\n',s)
s=s.replace('int sub_000000014029D7D0(','unsigned int sub_000000014029D7D0(').replace('unsigned unsigned','unsigned').replace('nOwnerGuid;                         // 0x12C','dwOwnerGUID;                        // 0x12C').replace('pUnit->nOwnerGuid','pUnit->dwOwnerGUID')
open(p,'w').write(s)
s=open(p).read()
s=re.sub(r'\bownerType\b','nOwnerType',s); s=re.sub(r'\bownerId\b','nOwnerId',s)
s=s.replace('sub_000000014045A950','CanApply').replace('sub_000000014027FE50','Animation').replace('const void* szFile','const char* szFile')
for v in ['sub_000000014045B980','sub_0000000140466EB0','sub_000000014045A8C0','sub_000000014029D440','sub_00000001403C9BB0','sub_000000014045AA40','ApplyState','sub_0000000140441530','sub_0000000140250EA0','sub_00000001403ADA40']:
    s=re.sub(r'(?m)^(?=\S)([^\n/]*\b%s\([^\n]*\);[^\n]*\n)(?!// iblis|// The ver)'%v,lambda m:m[1]+N,s)
open(p,'w').write(s)
s=open(p).read()
for v in ['Spawn','sub_00000001403B4C30','sub_00000001403B4DD0','sub_000000014045E530']:
    s=re.sub(r'(?m)^(?=\S)(?!static|inline)([^\n/]*\b%s\([^\n]*\);[^\n]*\n)(?!// iblis|// The ver)'%v,lambda m:m[1]+N,s)
i=s.find('struct SpawnArgs_140430680\n')
if i>=0:
    j=s.index('};\n',i); b=s[i:j]
    b=b.replace('nClassId;','n18;     ').replace('nMode;','n1C;  ').replace('nFlags;','n30;   ')
    s=s[:i]+b+s[j:]
    s=s.replace('tArgs.nClassId','tArgs.n18').replace('tArgs.nMode =','tArgs.n1C =').replace('tArgs.nFlags','tArgs.n30')
s=re.sub(r'\bpStatList;( *)// 0x088',r'stats;\1    // 0x088',s).replace('pUnit->pStatList','pUnit->stats')
s=re.sub(r'(?m)^(void sub_00000001403AAEE0\([^\n]*\);[^\n]*\n)(?!// iblis)',lambda m:m[1]+N,s)
open(p,'w').write(s)
