// bgs::protocol::authentication::v1::LogonQueueUpdateRequest::New, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::authentication::v1::LogonQueueUpdateRequest::SharedCtor() {
  _cached_size_ = 0;
  position_ = 0u;
  estimated_time_ = GOOGLE_ULONGLONG(0);
  eta_deviation_in_sec_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::authentication::v1::LogonQueueUpdateRequest::LogonQueueUpdateRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.authentication.v1.LogonQueueUpdateRequest)
}

IBLIS_SHDTOR void bgs::protocol::authentication::v1::LogonQueueUpdateRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::authentication::v1::LogonQueueUpdateRequest::~LogonQueueUpdateRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v1.LogonQueueUpdateRequest)
  SharedDtor();
}

// 0x00000001411CD460
bgs::protocol::authentication::v1::LogonQueueUpdateRequest* bgs::protocol::authentication::v1::LogonQueueUpdateRequest::New() const {
  return new LogonQueueUpdateRequest;
}
