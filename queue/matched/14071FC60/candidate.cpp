// WireFormatLite::ReadPrimitive<int32, TYPE_INT32> as protobuf 2.6.1 publishes it (wire_format_lite_inl.h), out of
// line here; CodedInputStream::ReadVarint32 and the fallback LTCG inlined from coded_stream.cc
// (coded_stream_ltcg.h).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/io/coded_stream_ltcg.h"

// 0x000000014071FC60
bool sub_000000014071FC60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::int32* value)
{
  ::google::protobuf::uint32 temp;
  if (!input->ReadVarint32(&temp)) return false;
  *value = static_cast< ::google::protobuf::int32>(temp);
  return true;
}
