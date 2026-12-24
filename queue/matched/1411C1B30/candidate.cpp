// bgs::protocol::session::v1::SessionQueueEndNotification::New, as protoc wrote it in session_service.pb.cc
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
static SessionQueueEndNotification* SessionQueueEndNotification_default_instance_;   // 0x0000000141E0FAE0
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::session::v1::SessionQueueEndNotification::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  identity_ = NULL;
  session_id_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  reason_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v1::SessionQueueEndNotification::SessionQueueEndNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.SessionQueueEndNotification)
}

// 0x00000001411C1B30
bgs::protocol::session::v1::SessionQueueEndNotification* bgs::protocol::session::v1::SessionQueueEndNotification::New() const {
  return new SessionQueueEndNotification;
}
