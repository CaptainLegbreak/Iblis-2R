// bgs::protocol::session::v1::GetSessionStateRequest::New, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GetSessionStateRequest* GetSessionStateRequest_default_instance_;   // 0x0000000141E0FB18
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::session::v1::GetSessionStateRequest::SharedCtor() {
  _cached_size_ = 0;
  handle_ = NULL;
  include_billing_disabled_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v1::GetSessionStateRequest::GetSessionStateRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.GetSessionStateRequest)
}

IBLIS_SHDTOR void bgs::protocol::session::v1::GetSessionStateRequest::SharedDtor() {
  if (this != GetSessionStateRequest_default_instance_) {
    delete handle_;
  }
}

IBLIS_DTOR bgs::protocol::session::v1::GetSessionStateRequest::~GetSessionStateRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.GetSessionStateRequest)
  SharedDtor();
}

// 0x00000001411BBCD0
bgs::protocol::session::v1::GetSessionStateRequest* bgs::protocol::session::v1::GetSessionStateRequest::New() const {
  return new GetSessionStateRequest;
}
