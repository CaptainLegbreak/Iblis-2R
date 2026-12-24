// bgs::protocol::session::v1::SessionQueueUpdatedNotification::New, as protoc wrote it in session_service.pb.cc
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
static SessionQueueUpdatedNotification* SessionQueueUpdatedNotification_default_instance_;   // 0x0000000141E0FB10
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::session::v1::SessionQueueUpdatedNotification::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  identity_ = NULL;
  session_id_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  position_ = 0u;
  avg_creation_time_ms_ = GOOGLE_ULONGLONG(0);
  queued_time_ms_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v1::SessionQueueUpdatedNotification::SessionQueueUpdatedNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.SessionQueueUpdatedNotification)
}

// 0x00000001411C10F0
bgs::protocol::session::v1::SessionQueueUpdatedNotification* bgs::protocol::session::v1::SessionQueueUpdatedNotification::New() const {
  return new SessionQueueUpdatedNotification;
}
