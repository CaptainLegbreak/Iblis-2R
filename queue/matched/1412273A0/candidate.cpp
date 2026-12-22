// bgs::protocol::ContentHandle::SerializeWithCachedSizes, as protoc wrote it in content_handle_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/content_handle_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412273A0
void bgs::protocol::ContentHandle::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.ContentHandle)
  // required fixed32 region = 1;
  if (has_region()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(1, this->region(), output);
  }

  // required fixed32 usage = 2;
  if (has_usage()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(2, this->usage(), output);
  }

  // required bytes hash = 3;
  if (has_hash()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      3, this->hash(), output);
  }

  // optional string proto_url = 4;
  if (has_proto_url()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->proto_url(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.ContentHandle)
}
