// classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventIntegerParam::New, as protoc wrote it in limited_time_event_common.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "rpc_external/v1/limited_time_event_common.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventIntegerParam::SharedCtor() {
  _cached_size_ = 0;
  value_integer_ = GOOGLE_LONGLONG(0);
  value_param_ = GOOGLE_LONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventIntegerParam::LimitedTimeEventIntegerParam()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventIntegerParam)
}

IBLIS_SHDTOR void classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventIntegerParam::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventIntegerParam::~LimitedTimeEventIntegerParam() {
  // @@protoc_insertion_point(destructor:classic.protocol.common_client.v1.limited_time_event.LimitedTimeEventIntegerParam)
  SharedDtor();
}

// 0x000000014141E120
classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventIntegerParam* classic::protocol::common_client::v1::limited_time_event::LimitedTimeEventIntegerParam::New() const {
  return new LimitedTimeEventIntegerParam;
}
