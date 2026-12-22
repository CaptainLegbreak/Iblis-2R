// bgs::protocol::session::v2::client::BillingState::ByteSize, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014127F740
int bgs::protocol::session::v2::client::BillingState::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .bgs.protocol.session.v2.client.BenefactorState benefactor = 1;
    if (has_benefactor()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->benefactor());
    }

    // optional bool billing_enabled = 2;
    if (has_billing_enabled()) {
      total_size += 1 + 1;
    }

    // optional bool free_session = 3;
    if (has_free_session()) {
      total_size += 1 + 1;
    }

    // optional bool using_life_time_license = 4;
    if (has_using_life_time_license()) {
      total_size += 1 + 1;
    }

    // optional bool using_subscription = 5;
    if (has_using_subscription()) {
      total_size += 1 + 1;
    }

    // optional uint32 consumption_game_time = 6;
    if (has_consumption_game_time()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->consumption_game_time());
    }

    // optional uint64 expire_time_ms = 7;
    if (has_expire_time_ms()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->expire_time_ms());
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
