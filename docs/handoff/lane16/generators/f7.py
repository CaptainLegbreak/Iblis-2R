# same body as 1407EF9F0, with the map as a parameter
S=open('/root/s/tx/1407EF9F0.cpp').read()
import re
def gen():
    s=S.replace('extern ClassMap_1407EF9F0* g_0000000141DEA130;   // 0x0000000141DEA130\n','').replace('// iblis: differs the class map seen with its first-used index and count\n','')
    s=s.replace('bool sub_00000001407EF9F0(void* pUnused, const Text_1407E5650& tName)','bool sub_00000001407F7E40(ClassMap_1407EF9F0* pMap, const Text_1407E5650& tName)').replace('    ClassMap_1407EF9F0* pMap = g_0000000141DEA130;\n','')
    s=s.replace('1407EF9F0','1407F7E40').replace('// Removes a class from the class registry by name: finds','// Removes an entry from a map by name: finds').replace('class','entry').replace('Class','Entry').replace('classes','entries')
    yield 'a',s
