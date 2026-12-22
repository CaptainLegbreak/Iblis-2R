// bgs::protocol::authentication::v2::client::LogonQueueState::New, as protoc wrote it in authentication_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/authentication_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::authentication::v2::client::LogonQueueState::SharedCtor() {
  _cached_size_ = 0;
  position_ = 0u;
  estimated_queue_exit_time_s_ = GOOGLE_ULONGLONG(0);
  exit_time_deviation_s_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::authentication::v2::client::LogonQueueState::LogonQueueState()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.authentication.v2.client.LogonQueueState)
}

IBLIS_SHDTOR void bgs::protocol::authentication::v2::client::LogonQueueState::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::authentication::v2::client::LogonQueueState::~LogonQueueState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v2.client.LogonQueueState)
  SharedDtor();
}

// 0x000000014128A9F0
bgs::protocol::authentication::v2::client::LogonQueueState* bgs::protocol::authentication::v2::client::LogonQueueState::New() const {
  return new LogonQueueState;
}
