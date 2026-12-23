// bgs::protocol::session::v1::GetSessionStateResponse::ByteSize, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(const ::bgs::protocol::account::v1::GameAccountHandle& value);   // 0x000000014118E1C0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411BC780
int bgs::protocol::session::v1::GetSessionStateResponse::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once here, as the image does (LTCG); protoc has this->x() below
    const GetSessionStateResponse* default_instance = default_instance_;
    // optional .bgs.protocol.account.v1.GameAccountHandle handle = 1 [deprecated = true];
    if (has_handle()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (handle_ != NULL ? *handle_ : *default_instance->handle_));
    }

    // optional .bgs.protocol.session.v1.SessionState session = 2;
    if (has_session()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (session_ != NULL ? *session_ : *default_instance->session_));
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
