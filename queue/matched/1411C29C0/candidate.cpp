// RepeatedPtrField<bgs::protocol::session::v1::SessionState>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace session { namespace v1 { class SessionState; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::session::v1::SessionState* RepeatedPtrField< ::bgs::protocol::session::v1::SessionState>::Add();   // 0x00000001411C29C0
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SessionState* SessionState_default_instance_;   // 0x0000000141E10460
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::session::v1::SessionState::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  handle_ = NULL;
  client_address_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  last_tick_time_ = GOOGLE_ULONGLONG(0);
  create_time_ = GOOGLE_ULONGLONG(0);
  parental_controls_active_ = false;
  location_ = NULL;
  using_igr_address_ = false;
  has_benefactor_ = false;
  igr_id_ = NULL;
  deductible_ = false;
  expire_time_ms_ = GOOGLE_ULONGLONG(0);
  mac_address_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  igr_paid_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v1::SessionState::SessionState()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.SessionState)
}

IBLIS_SHDTOR void bgs::protocol::session::v1::SessionState::SharedDtor() {
  if (client_address_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete client_address_;
  }
  if (mac_address_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete mac_address_;
  }
  if (this != SessionState_default_instance_) {
    delete handle_;
    delete location_;
    delete igr_id_;
  }
}

IBLIS_DTOR bgs::protocol::session::v1::SessionState::~SessionState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.SessionState)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x00000001411C29C0
template <> ::bgs::protocol::session::v1::SessionState* RepeatedPtrField< ::bgs::protocol::session::v1::SessionState>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
