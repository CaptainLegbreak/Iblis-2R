// bgs::protocol::authentication::v2::client::ExternalChallengeNotification::New, as protoc wrote it in authentication_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/authentication_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace authentication {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ExternalChallengeNotification* ExternalChallengeNotification_default_instance_;   // 0x0000000141E10390
}  // namespace client
}  // namespace v2
}  // namespace authentication
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::authentication::v2::client::ExternalChallengeNotification::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  request_token_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  payload_type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  payload_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::authentication::v2::client::ExternalChallengeNotification::ExternalChallengeNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.authentication.v2.client.ExternalChallengeNotification)
}

// 0x000000014128C840
bgs::protocol::authentication::v2::client::ExternalChallengeNotification* bgs::protocol::authentication::v2::client::ExternalChallengeNotification::New() const {
  return new ExternalChallengeNotification;
}
