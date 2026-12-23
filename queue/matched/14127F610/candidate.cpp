// bgs::protocol::session::v2::client::BillingState::SerializeWithCachedSizesToArray, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_UInt64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/session_types.ltcg.h"

// 0x000000014127F610
::google::protobuf::uint8* bgs::protocol::session::v2::client::BillingState::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.session.v2.client.BillingState)
  // optional .bgs.protocol.session.v2.client.BenefactorState benefactor = 1;
  if (has_benefactor()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->benefactor(), target);
  }

  // optional bool billing_enabled = 2;
  if (has_billing_enabled()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(2, this->billing_enabled(), target);
  }

  // optional bool free_session = 3;
  if (has_free_session()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(3, this->free_session(), target);
  }

  // optional bool using_life_time_license = 4;
  if (has_using_life_time_license()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(4, this->using_life_time_license(), target);
  }

  // optional bool using_subscription = 5;
  if (has_using_subscription()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(5, this->using_subscription(), target);
  }

  // optional uint32 consumption_game_time = 6;
  if (has_consumption_game_time()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(6, this->consumption_game_time(), target);
  }

  // optional uint64 expire_time_ms = 7;
  if (has_expire_time_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(7, this->expire_time_ms(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.session.v2.client.BillingState)
  return target;
}
