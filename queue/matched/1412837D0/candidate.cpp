// bgs::protocol::profanity::v1::WordFilter::SerializeWithCachedSizesToArray, as protoc wrote it in profanity_filter_config.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/profanity_filter_config.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412837D0
::google::protobuf::uint8* bgs::protocol::profanity::v1::WordFilter::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.profanity.v1.WordFilter)
  // required string type = 1;
  if (has_type()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->type(), target);
  }

  // required string regex = 2;
  if (has_regex()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->regex(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.profanity.v1.WordFilter)
  return target;
}
