// bgs::protocol::session::v2::client::BillingState::SerializeWithCachedSizes, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014127F440
void bgs::protocol::session::v2::client::BillingState::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.session.v2.client.BillingState)
  // optional .bgs.protocol.session.v2.client.BenefactorState benefactor = 1;
  if (has_benefactor()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->benefactor(), output);
  }

  // optional bool billing_enabled = 2;
  if (has_billing_enabled()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(2, this->billing_enabled(), output);
  }

  // optional bool free_session = 3;
  if (has_free_session()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->free_session(), output);
  }

  // optional bool using_life_time_license = 4;
  if (has_using_life_time_license()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(4, this->using_life_time_license(), output);
  }

  // optional bool using_subscription = 5;
  if (has_using_subscription()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(5, this->using_subscription(), output);
  }

  // optional uint32 consumption_game_time = 6;
  if (has_consumption_game_time()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(6, this->consumption_game_time(), output);
  }

  // optional uint64 expire_time_ms = 7;
  if (has_expire_time_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(7, this->expire_time_ms(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.session.v2.client.BillingState)
}
