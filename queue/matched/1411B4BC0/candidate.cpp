// bgs::protocol::session::v1::UpdateSessionRequest::mutable_options, as protoc wrote it in session_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_UpdateSessionRequest_options
#include "bgs/low/pb/client/session_service.pb.h"
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::session::v1::SessionOptions::SharedCtor() {
  _cached_size_ = 0;
  billing_ = true;
  presence_ = true;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v1::SessionOptions::SessionOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.SessionOptions)
}

IBLIS_SHDTOR void bgs::protocol::session::v1::SessionOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v1::SessionOptions::~SessionOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.SessionOptions)
  SharedDtor();
}

// 0x00000001411B4BC0
::bgs::protocol::session::v1::SessionOptions* bgs::protocol::session::v1::UpdateSessionRequest::mutable_options() {
  set_has_options();
  if (options_ == NULL) options_ = new ::bgs::protocol::session::v1::SessionOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.session.v1.UpdateSessionRequest.options)
  return options_;
}
