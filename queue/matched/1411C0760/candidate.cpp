// bgs::protocol::session::v1::SessionGameTimeWarningNotification::New, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SessionGameTimeWarningNotification* SessionGameTimeWarningNotification_default_instance_;   // 0x0000000141E0FAC0
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::session::v1::SessionGameTimeWarningNotification::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  identity_ = NULL;
  session_id_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  remaining_time_duration_min_ = 0u;
  restriction_type_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v1::SessionGameTimeWarningNotification::SessionGameTimeWarningNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.SessionGameTimeWarningNotification)
}

// 0x00000001411C0760
bgs::protocol::session::v1::SessionGameTimeWarningNotification* bgs::protocol::session::v1::SessionGameTimeWarningNotification::New() const {
  return new SessionGameTimeWarningNotification;
}
