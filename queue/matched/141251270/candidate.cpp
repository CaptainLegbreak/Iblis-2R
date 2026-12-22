// bgs::protocol::notification::v1::UnsubscribeRequest::New, as protoc wrote it in notification_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/notification_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static UnsubscribeRequest* UnsubscribeRequest_default_instance_;   // 0x0000000141E10128
}  // namespace v1
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::notification::v1::UnsubscribeRequest::SharedCtor() {
  _cached_size_ = 0;
  subscription_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::notification::v1::UnsubscribeRequest::UnsubscribeRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.notification.v1.UnsubscribeRequest)
}

IBLIS_SHDTOR void bgs::protocol::notification::v1::UnsubscribeRequest::SharedDtor() {
  if (this != UnsubscribeRequest_default_instance_) {
    delete subscription_;
  }
}

IBLIS_DTOR bgs::protocol::notification::v1::UnsubscribeRequest::~UnsubscribeRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.notification.v1.UnsubscribeRequest)
  SharedDtor();
}

// 0x0000000141251270
bgs::protocol::notification::v1::UnsubscribeRequest* bgs::protocol::notification::v1::UnsubscribeRequest::New() const {
  return new UnsubscribeRequest;
}
