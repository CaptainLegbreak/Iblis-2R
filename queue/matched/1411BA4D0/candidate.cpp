// bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::New, as protoc wrote it in session_service.pb.cc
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
static GetSessionStateByBenefactorRequest* GetSessionStateByBenefactorRequest_default_instance_;   // 0x0000000141E0FAC8
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  benefactor_handle_ = NULL;
  include_billing_disabled_ = false;
  benefactor_uuid_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::GetSessionStateByBenefactorRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.GetSessionStateByBenefactorRequest)
}

IBLIS_SHDTOR void bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::SharedDtor() {
  if (benefactor_uuid_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete benefactor_uuid_;
  }
  if (this != GetSessionStateByBenefactorRequest_default_instance_) {
    delete benefactor_handle_;
  }
}

IBLIS_DTOR bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::~GetSessionStateByBenefactorRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.GetSessionStateByBenefactorRequest)
  SharedDtor();
}

// 0x00000001411BA4D0
bgs::protocol::session::v1::GetSessionStateByBenefactorRequest* bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::New() const {
  return new GetSessionStateByBenefactorRequest;
}
