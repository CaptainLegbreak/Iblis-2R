# pbtoarray.py with WriteFixed64ToArray (0x1409F2A80), which it does not know; defined in the draft itself
import sys,os,subprocess
R=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(R); sys.path.insert(0,R+'/tools')
import pbtoarray as P
P.WRITERS[0x1409F2A80]='Fixed64'
va=sys.argv[1].upper().replace('0X','').lstrip('0'); t='--try' in sys.argv
sys.argv=[a for a in sys.argv if a!='--try']
P.main()
f='work/%s/pbtoarray_draft.cpp'%va; s=open(f).read()
inc='#include "google/protobuf/wire_format.h"\n'
D='''
namespace google {
namespace protobuf {
namespace internal {
namespace {

// WireFormatLite::WriteFixed64ToArray, out of line in the image (as in wire_format_lite_array_ltcg.h).
// 0x00000001409F2A80
__declspec(noinline) uint8* WireFormatLite_WriteFixed64ToArray(int field_number, uint64 value, uint8* target) {
  return Inline_WriteFixed64ToArray(field_number, value, target);
}

}  // namespace
}  // namespace internal
}  // namespace protobuf
}  // namespace google
'''
if 'WireFormatLite_WriteFixed64ToArray' in s: s=s.replace(inc,inc+D,1); open(f,'w').write(s)
if t:
    open('work/%s/candidate.cpp'%va,'w').write(s)
    print(subprocess.run(['env','-u','TMPDIR','python3','tools/match.py','0x'+va,'--scratch'],capture_output=True,text=True).stdout)
