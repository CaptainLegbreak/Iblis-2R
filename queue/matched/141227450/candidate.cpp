// bgs::protocol::ContentHandle::SerializeWithCachedSizesToArray, as protoc wrote it in content_handle_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Fixed32
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/content_handle_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/content_handle_types.ltcg.h"

// 0x0000000141227450
::google::protobuf::uint8* bgs::protocol::ContentHandle::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.ContentHandle)
  // required fixed32 region = 1;
  if (has_region()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed32ToArray(1, this->region(), target);
  }

  // required fixed32 usage = 2;
  if (has_usage()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed32ToArray(2, this->usage(), target);
  }

  // required bytes hash = 3;
  if (has_hash()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteBytesToArray(
        3, this->hash(), target);
  }

  // optional string proto_url = 4;
  if (has_proto_url()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        4, this->proto_url(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.ContentHandle)
  return target;
}
