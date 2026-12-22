// bgs::protocol::authentication::v2::client::LogonCompleteNotification::New, as protoc wrote it in authentication_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/authentication_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace authentication {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static LogonCompleteNotification* LogonCompleteNotification_default_instance_;   // 0x0000000141E10380
}  // namespace client
}  // namespace v2
}  // namespace authentication
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::authentication::v2::client::LogonCompleteNotification::SharedCtor() {
  _cached_size_ = 0;
  error_code_ = 0u;
  record_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::authentication::v2::client::LogonCompleteNotification::LogonCompleteNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.authentication.v2.client.LogonCompleteNotification)
}

IBLIS_SHDTOR void bgs::protocol::authentication::v2::client::LogonCompleteNotification::SharedDtor() {
  if (this != LogonCompleteNotification_default_instance_) {
    delete record_;
  }
}

IBLIS_DTOR bgs::protocol::authentication::v2::client::LogonCompleteNotification::~LogonCompleteNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v2.client.LogonCompleteNotification)
  SharedDtor();
}

// 0x000000014128B780
bgs::protocol::authentication::v2::client::LogonCompleteNotification* bgs::protocol::authentication::v2::client::LogonCompleteNotification::New() const {
  return new LogonCompleteNotification;
}
