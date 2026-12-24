// bgs::protocol::BGSMessageOptions::SerializeWithCachedSizesToArray, as protoc wrote it in message_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/global_extensions/message_options.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/global_extensions/message_options.ltcg.h"

// 0x00000001411240C0
::google::protobuf::uint8* bgs::protocol::BGSMessageOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.BGSMessageOptions)
  // optional bool custom_select_shard = 1;
  if (has_custom_select_shard()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(1, this->custom_select_shard(), target);
  }

  // optional bool custom_validator = 2;
  if (has_custom_validator()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(2, this->custom_validator(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.BGSMessageOptions)
  return target;
}
