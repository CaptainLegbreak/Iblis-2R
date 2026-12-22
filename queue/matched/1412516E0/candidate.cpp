// bgs::protocol::notification::v1::PublishRequest::New, as protoc wrote it in notification_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "bgs/low/pb/client/notification_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::notification::v1::PublishRequest::SharedCtor() {
  _cached_size_ = 0;
  target_ = NULL;
  notification_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::notification::v1::PublishRequest::PublishRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.notification.v1.PublishRequest)
}

// 0x00000001412516E0
bgs::protocol::notification::v1::PublishRequest* bgs::protocol::notification::v1::PublishRequest::New() const {
  return new PublishRequest;
}
