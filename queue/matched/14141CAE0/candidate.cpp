// classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus::New, as protoc wrote it in limited_time_event_common.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "rpc_external/v1/limited_time_event_common.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus::SharedCtor() {
  _cached_size_ = 0;
  end_epoch_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus::LimitedTimeEventStatus()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventStatus)
}

IBLIS_SHDTOR void classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus::~LimitedTimeEventStatus() {
  // @@protoc_insertion_point(destructor:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventStatus)
  SharedDtor();
}

// 0x000000014141CAE0
classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus* classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventStatus::New() const {
  return new LimitedTimeEventStatus;
}
