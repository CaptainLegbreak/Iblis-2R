#!/usr/bin/env python3
"""The markers two overloads of one class carry stay apart, and scopes are read through export macros and templates."""
import os, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common

SOURCE = '''namespace a {
class LIBPROTOBUF_EXPORT X : public M {
 public:
  X();   // 0x0000000140000001
  X(const X& from);   // 0x0000000140000002
  void MergeFrom(const ::google::protobuf::Message& from);   // 0x0000000140000003
  void MergeFrom(const X& from);   // 0x0000000140000004
};
template <class T> struct Box : Base
{
    void Clear();   // 0x0000000140000005
};
template <>
int Size< ::a::v1::Id>(const ::a::v1::Id& value);   // 0x0000000140000006
template <>
int Size< ::a::v2::Id>(const ::a::v2::Id& value);   // 0x0000000140000007
}
'''
with tempfile.TemporaryDirectory() as d:
    p = os.path.join(d, 'x.cpp')
    open(p, 'w').write(SOURCE)
    _, refs = common.markers(p)
    for name, want in (('??0X@a@@QEAA@XZ', 1), ('??0X@a@@QEAA@AEBV01@@Z', 2),
                       ('?MergeFrom@X@a@@UEAAXAEBVMessage@protobuf@google@@@Z', 3), ('?MergeFrom@X@a@@QEAAXAEBV12@@Z', 4)):
        got = common.overload_marker(name, common.undecorate_base(name))
        assert got == 0x140000000 + want, (name, got)
    assert refs['QUAL:a::Box::Clear'] == 0x140000005, refs
    for name, want in (('??$Size@VId@v1@a@@@a@@YAHAEBVId@v1@0@@Z', 6), ('??$Size@VId@v2@a@@@a@@YAHAEBVId@v2@0@@Z', 7)):
        assert refs['QUAL:spec:' + common.mangled_spec(name)] == 0x140000000 + want, name
print('ok: overloads, same-named types and scoped classes each keep their own marker')
