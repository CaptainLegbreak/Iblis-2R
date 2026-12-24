// bgs::protocol::session::v1::RefreshSessionKeyRequest::New, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static RefreshSessionKeyRequest* RefreshSessionKeyRequest_default_instance_;   // 0x0000000141E0FB00
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::session::v1::RefreshSessionKeyRequest::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  session_key_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  account_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v1::RefreshSessionKeyRequest::RefreshSessionKeyRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.RefreshSessionKeyRequest)
}

IBLIS_SHDTOR void bgs::protocol::session::v1::RefreshSessionKeyRequest::SharedDtor() {
  if (session_key_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete session_key_;
  }
  if (this != RefreshSessionKeyRequest_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v1::RefreshSessionKeyRequest::~RefreshSessionKeyRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.RefreshSessionKeyRequest)
  SharedDtor();
}

// 0x00000001411BD3A0
bgs::protocol::session::v1::RefreshSessionKeyRequest* bgs::protocol::session::v1::RefreshSessionKeyRequest::New() const {
  return new RefreshSessionKeyRequest;
}
