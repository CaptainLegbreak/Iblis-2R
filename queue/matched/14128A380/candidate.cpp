// bgs::protocol::authentication::v2::client::LogonRecord::ByteSize, as protoc wrote it in authentication_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/authentication_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/authentication_types.ltcg.h"

// 0x000000014128A380
int bgs::protocol::authentication::v2::client::LogonRecord::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint64 account_id = 1;
    if (has_account_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->account_id());
    }

    // optional string battle_tag = 3;
    if (has_battle_tag()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->battle_tag());
    }

    // optional string geoip_country = 4;
    if (has_geoip_country()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->geoip_country());
    }

    // optional bytes session_key = 5;
    if (has_session_key()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->session_key());
    }

    // optional bool employee_only_mode = 6;
    if (has_employee_only_mode()) {
      total_size += 1 + 1;
    }

  }
  // repeated .bgs.protocol.account.v2.GameAccountHandle game_account = 2;
  total_size += 1 * this->game_account_size();
  for (int i = 0; i < this->game_account_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->game_account(i));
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
