// bgs::protocol::EntityIdRestriction::SerializeWithCachedSizesToArray, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/global_extensions/field_options.ltcg.h"

// 0x0000000141294230
::google::protobuf::uint8* bgs::protocol::EntityIdRestriction::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.EntityIdRestriction)
  // optional bool needed = 1;
  if (has_needed()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(1, this->needed(), target);
  }

  // optional .bgs.protocol.EntityIdRestriction.Kind kind = 2;
  if (has_kind()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      2, this->kind(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.EntityIdRestriction)
  return target;
}
