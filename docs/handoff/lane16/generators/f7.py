# same body as 14077E8D0, with the map as a parameter
S=open('/root/s/tx/14077E8D0.cpp').read()
import re
def gen():
    s=S.replace('extern ClassMap_14077E8D0* g_0000000141CFAF30;   // 0x0000000141CFAF30\n','').replace('// iblis: differs the class map seen with its first-used index and count\n','')
    s=s.replace('bool sub_000000014077E8D0(void* pUnused, const Text_140774530& tName)','bool sub_0000000140786D20(ClassMap_14077E8D0* pMap, const Text_140774530& tName)').replace('    ClassMap_14077E8D0* pMap = g_0000000141CFAF30;\n','')
    s=s.replace('14077E8D0','140786D20').replace('// Removes a class from the class registry by name: finds','// Removes an entry from a map by name: finds').replace('class','entry').replace('Class','Entry').replace('classes','entries')
    yield 'a',s
