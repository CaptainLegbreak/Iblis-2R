// bgs::protocol::session::v2::client::SessionVariables::SerializeWithCachedSizesToArray, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/session_types.ltcg.h"

// 0x0000000141282040
::google::protobuf::uint8* bgs::protocol::session::v2::client::SessionVariables::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.session.v2.client.SessionVariables)
  // optional uint32 creation_timeout_s = 1;
  if (has_creation_timeout_s()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(1, this->creation_timeout_s(), target);
  }

  // optional uint32 recommended_mark_alive_interval_s = 2;
  if (has_recommended_mark_alive_interval_s()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(2, this->recommended_mark_alive_interval_s(), target);
  }

  // optional uint32 max_mark_alive_interval_s = 3;
  if (has_max_mark_alive_interval_s()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(3, this->max_mark_alive_interval_s(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.session.v2.client.SessionVariables)
  return target;
}
