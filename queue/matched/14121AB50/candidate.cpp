// bgs::protocol::account::v1::GameAccountSessionNotification::ByteSize, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(const ::bgs::protocol::account::v1::GameAccountHandle& value);   // 0x000000014118E1C0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::CAIS>(const ::bgs::protocol::account::v1::CAIS& value);   // 0x00000001411906D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// account_types.pb.cc, inlined here by link-time code generation
__forceinline int bgs::protocol::account::v1::GameSessionUpdateInfo::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .bgs.protocol.account.v1.CAIS cais = 8;
    if (has_cais()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->cais());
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

// 0x000000014121AB50
int bgs::protocol::account::v1::GameAccountSessionNotification::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once here, as the image does (LTCG); protoc has this->x() below
    const GameAccountSessionNotification* default_instance = default_instance_;
    // optional .bgs.protocol.account.v1.GameAccountHandle game_account = 1;
    if (has_game_account()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (game_account_ != NULL ? *game_account_ : *default_instance->game_account_));
    }

    // optional .bgs.protocol.account.v1.GameSessionUpdateInfo session_info = 2;
    if (has_session_info()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (session_info_ != NULL ? *session_info_ : *default_instance->session_info_));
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
